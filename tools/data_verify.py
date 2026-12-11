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
A section bound by section_ranges is compared range by range instead: each
range's bytes (its own R_MIPS_32 words patched) at that range's original address;
bytes outside the ranges are no relocation's target (mips_reloc.section_ranges).
Use isolated translation units when a section contains unrelated local data.
"""
import struct

# tools/link_build.py --data sets this: each owned-data result then also names its object section,
# offset and resolved words. Off by default, so checker output is unchanged.
REPORT_SOURCES = False

from mips_reloc import (RelocationError, Resolver, section_name, signed32,
                        symbol_table, u32)


def verify_owned_data(ref, obj, target, candidate, object_name, bindings=None, asm=None):
    resolver = Resolver(ref, obj, target, candidate, object_name, bindings, asm)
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
        if index in resolver.ranges:
            # section_ranges: the section's ranges are its owned data.
            if index not in mapped:
                mapped[index] = None
                pending.append(index)
            return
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
        section = obj.sections[index]
        rows = tables.get(index, [])
        if mapped[index] is None:
            # section_ranges: every range is compared at its own original address;
            # bytes outside the ranges are no relocation's target (mips_reloc.section_ranges).
            pieces = [(r['offset'], r['size'], r['address']) for r in resolver.ranges[index]]
        else:
            pieces = [(0, section[5], mapped[index])]
        for piece_start, piece_size, base in pieces:
            checks.append(compare_piece(ref, obj, resolver, index, section, rows, piece_start, piece_size, base,
                                        mapped[index] is None, own))
    return checks


def compare_piece(ref, obj, resolver, index, section, rows, start, size, base, ranged, own):
    """Patch R_MIPS_32 words of section bytes [start, start + size) and compare at base."""
    limit = u32(base + size, 'owned-data end')
    matches = [(i, s) for i, s in enumerate(ref.sections)
               if s[1] in (1, 8) and s[2] & 2 and not s[2] & 4
               and s[3] <= base and limit <= s[3] + s[5]]
    if len(matches) != 1:
        raise RelocationError('owned-data binding outside unique original data section')
    reference_index, reference_section = matches[0]
    # NOBITS describes zero-initialized memory, not bytes at sh_offset.
    # Validate its entire mapped range before allocating that memory image.
    if section[1] == 8:
        if any(kind for offset, kind, symbol, form, explicit in rows):
            raise RelocationError('unsupported owned-data relocation in NOBITS section')
        data = bytearray(size)
    else:
        data = bytearray(obj.section_bytes(index)[start:start + size])
    if len({form for offset, kind, symbol, form, explicit in rows}) > 1:
        raise RelocationError('mixed nonempty REL and RELA owned-data relocations are not supported')
    occupied = set()
    count = 0
    targets = []
    resolved = []   # [offset in this piece, value]: what a linker writes there (report only, no verdict change)
    for offset, kind, symbol, form, explicit in rows:
        if kind == 0:
            continue
        if ranged:
            # Words outside every range are not compared, so not relocated here.
            if offset + 4 <= start or offset >= start + size:
                continue
            if offset < start or offset + 4 > start + size:
                raise RelocationError('owned-data relocation crosses a section_ranges edge')
        if kind != 2:
            raise RelocationError('unsupported owned-data relocation (requires R_MIPS_32)')
        if offset % 4 or offset + 4 > start + size:
            raise RelocationError('unaligned/out-of-bounds owned-data relocation')
        if offset in occupied:
            raise RelocationError('overlapping owned-data relocations')
        occupied.add(offset)
        local = offset - start
        if form == 4:
            if struct.unpack_from('<I', data, local)[0]:
                raise RelocationError('RELA owned-data relocation field has nonzero in-place bits')
            addend = explicit
        else:
            addend = signed32(struct.unpack_from('<I', data, local)[0])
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
            address, unused = resolver.resolve_at(symbol, addend)
            value = u32(address + addend, 'owned-data R_MIPS_32 result')
            own(symbol)
        struct.pack_into('<I', data, local, value)
        resolved.append([local, value])
        count += 1
    reference_offset = base - reference_section[3]
    expected = (bytes(size) if reference_section[1] == 8 else
                ref.section_bytes(reference_index)[reference_offset:reference_offset + size])
    exact = bytes(data) == expected
    result = dict(section=section_name(obj, index), original_address=hex(base),
                  size=len(data), relocation_count=count,
                  status='MATCH' if exact else 'MISMATCH')
    if ranged:
        result['range_offset'] = hex(start)
    if REPORT_SOURCES:
        # Where the compared bytes come from, for the data link stage (tools/link_build.py --data).
        result['object_section_index'] = index
        result['object_offset'] = start
        result['object_nobits'] = section[1] == 8
        result['resolved_words'] = resolved
    if targets:
        result['code_targets'] = targets
    if not exact:
        result['first_difference_offset'] = hex(next(i for i, pair in enumerate(zip(data, expected)) if pair[0] != pair[1]))
    return result
