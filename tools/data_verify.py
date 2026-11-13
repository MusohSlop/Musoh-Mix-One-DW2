"""Verify the generated data owned by a relocated function's object.

Mapping a section supplies its address, never its contents. All reachable owned
data sections are compared in full, after supported data pointer relocations
(R_MIPS_32, REL or RELA; RELA uses its explicit addend over a zero field).

Per relocated word at offset o with symbol S and addend A (in-place for REL):
  * S in this object's code section, D = S.st_value + A:
      D in the selected function [start, end):   V = T + (D - start)
      else D in one sized object FUNC F:         V = orig(F) + (D - F.st_value)
    orig(F) comes from an explicit symbol binding or the unique original symbol
    of F's name (as for code relocations) and must be an original FUNC longer
    than D - F.st_value. Anything else is INVALID.
  * S COMMON: V = orig(S) + A, orig(S) the unique same-named original object of
    S's size, in one NOBITS data section (Resolver.common).
  * other S: V = resolve(S) + A, and S's own data section is compared too.
The patched section must equal the original bytes at its bound base.
Use isolated translation units when a section contains unrelated local data.
"""
import struct

from mips_reloc import (RelocationError, Resolver, section_name, signed32,
                        symbol_table, u32)


def verify_owned_data(ref, obj, target, candidate, object_name, bindings=None):
    resolver = Resolver(ref, obj, target, candidate, object_name, bindings)
    tables = {}
    for index, section in enumerate(obj.sections):
        if section[1] not in (4, 9):
            continue
        if not 0 < section[7] < len(obj.sections):
            raise RelocationError('invalid owned-data relocation target section')
        stride = 8 if section[1] == 9 else 12
        if section[9] != stride or section[5] % stride:
            raise RelocationError('invalid owned-data relocation table')
        symbols = symbol_table(obj, section[6])
        rows = tables.setdefault(section[7], [])
        raw = obj.section_bytes(index)
        for position in range(0, len(raw), stride):
            offset, info = struct.unpack_from('<II', raw, position)
            if info >> 8 >= len(symbols):
                raise RelocationError('owned-data relocation symbol index out of range')
            # RELA (form 4) carries an explicit addend; REL (form 9) keeps it in place.
            addend = struct.unpack_from('<i', raw, position + 8)[0] if stride == 12 else None
            rows.append((offset, info & 255, symbols[info >> 8], section[1], addend))

    mapped = {}
    pending = []

    def own(symbol):
        index = symbol['section']
        if not 0 < index < len(obj.sections):
            return
        section = obj.sections[index]
        if section[2] & 4:
            return
        if section[1] not in (1, 8) or not section[2] & 2:
            raise RelocationError('unsupported owned-data section: ' + section_name(obj, index))
        address, unused = resolver.resolve(symbol)
        base = u32(address - symbol['value'], 'owned-data section base')
        if index in mapped and mapped[index] != base:
            raise RelocationError('inconsistent owned-data section bindings')
        if index not in mapped:
            mapped[index] = base
            pending.append(index)

    start = candidate['offset']
    end = start + candidate['size']
    for offset, kind, symbol, form, explicit in tables.get(candidate['section'], []):
        if kind and offset < end and offset + 4 > start:
            own(symbol)

    checks = []
    while pending:
        index = pending.pop(0)
        base = mapped[index]
        section = obj.sections[index]
        size = section[5]
        limit = u32(base + size, 'owned-data end')
        matches = [(i, section) for i, section in enumerate(ref.sections)
                   if section[1] in (1, 8) and section[2] & 2 and not section[2] & 4
                   and section[3] <= base and limit <= section[3] + section[5]]
        if len(matches) != 1:
            raise RelocationError('owned-data binding outside unique original data section')
        reference_index, reference_section = matches[0]
        # NOBITS describes zero-initialized memory, not bytes at sh_offset.
        # Validate its entire mapped range before allocating that memory image.
        if section[1] == 8:
            if any(kind for offset, kind, symbol, form, explicit in tables.get(index, [])):
                raise RelocationError('unsupported owned-data relocation in NOBITS section')
            data = bytearray(size)
        else:
            data = bytearray(obj.section_bytes(index))
        if len({form for offset, kind, symbol, form, explicit in tables.get(index, [])}) > 1:
            raise RelocationError('mixed nonempty REL and RELA owned-data relocations are not supported')
        occupied = set()
        count = 0
        targets = []
        for offset, kind, symbol, form, explicit in tables.get(index, []):
            if kind == 0:
                continue
            if kind != 2:
                raise RelocationError('unsupported owned-data relocation (requires R_MIPS_32)')
            if offset % 4 or offset + 4 > len(data):
                raise RelocationError('unaligned/out-of-bounds owned-data relocation')
            if offset in occupied:
                raise RelocationError('overlapping owned-data relocations')
            occupied.add(offset)
            if form == 4:
                if struct.unpack_from('<I', data, offset)[0]:
                    raise RelocationError('RELA owned-data relocation field has nonzero in-place bits')
                addend = explicit
            else:
                addend = signed32(struct.unpack_from('<I', data, offset)[0])
            symbol_section = symbol['section']
            if 0 < symbol_section < len(obj.sections) and obj.sections[symbol_section][2] & 4:
                # A section/local label is an offset in this object's text, not
                # an independently placed copy of the reference .text section:
                # it binds through the object function containing it (inside the
                # selected function, its original address; else that function's
                # original address by name, as for code relocations).
                value, source = resolver.code_target(symbol, addend)
                if source != 'selected_function':
                    targets.append(dict(offset=hex(offset), binding=source, resolved=hex(value)))
            else:
                address, unused = resolver.resolve(symbol)
                value = u32(address + addend, 'owned-data R_MIPS_32 result')
                own(symbol)
            struct.pack_into('<I', data, offset, value)
            count += 1
        reference_offset = base - reference_section[3]
        expected = (bytes(size) if reference_section[1] == 8 else
                    ref.section_bytes(reference_index)[reference_offset:reference_offset + size])
        exact = bytes(data) == expected
        result = dict(section=section_name(obj, index), original_address=hex(base),
                      size=len(data), relocation_count=count,
                      status='MATCH' if exact else 'MISMATCH')
        if targets:
            result['code_targets'] = targets
        if not exact:
            result['first_difference_offset'] = hex(next(i for i, pair in enumerate(zip(data, expected)) if pair[0] != pair[1]))
        checks.append(result)
    return checks
