#!/usr/bin/env python3
"""Link freshly verified recovered functions at their original addresses.

GNU ld resolves normalized MIPS relocations in compiler-produced function
fragments. Remaining executable bytes are explicitly retained from the reference.
This first integration stage does not regenerate data, debug tables or headers.
Existing sources, matching flags, checker and status ledger are never changed.

--region R links a region executable (config/regions/R/region.json, e.g. us: SLUS_200.79) the same
way: it selects the exact rows of status/R/ledger.json (region addresses), compiles their units with
the region's define, checks each function at its region address with the bindings
tools/verify_all.py --region derives (verify_all.region_unit_bindings), places the header-inline
copies of config/regions/R/inline_copies.json, and compares the image with the region executable.
Without --region nothing differs from the Japanese link.
"""
from __future__ import annotations
import argparse
import concurrent.futures
import csv
import hashlib
import json
import struct
import subprocess
import sys
import time
from collections import Counter
from pathlib import Path

import check
from data_verify import verify_owned_data
from mips_reloc import NAMES, all_symbols, asm_alignments, reference_value, relocate_function, section_name
import verify_all

ROOT = Path(__file__).resolve().parents[1]
ORIGINAL_SHA256 = 'e78b7c84f80a598af2366556139f2e0460dba63b6aed224aa785e91ec46a025e'
RELOCATION_TYPES = {name: kind for kind, name in NAMES.items() if kind}
REGION = None        # tools/region.Region of a --region run; None links the Japanese SLPM_620.05
REGION_CFG = None    # config/regions/<region>/region.json
REGION_MAP = {}      # Japanese address -> region address (config/regions/<region>/functions.csv)
JP_INVENTORY = {}    # Japanese functions.csv rows by address (region binding derivation)


def set_region(name):
    """Link against config/regions/<name> and compile with its define, as tools/verify_all.py --region does."""
    global REGION, REGION_CFG
    import region as region_mod
    REGION_CFG = region_mod.region_config(name)
    REGION = region_mod.Region(name)
    REGION_MAP.clear()
    REGION_MAP.update(region_mod.load_map(name)[1])
    JP_INVENTORY.clear()
    JP_INVENTORY.update({int(row['address'], 0): row for row in csv.DictReader(open(ROOT / 'functions.csv', encoding='utf-8'))})
    verify_all.REGION_DEFINE = REGION_CFG.get('define')
    verify_all.REGION = REGION   # verify_all.build keeps the assembly for region section_ranges (wants_asm)


def region_name():
    return None if REGION is None else REGION.region


def reference_path():
    """The executable this run reproduces: SLPM_620.05, or the region executable."""
    return verify_all.ORIGINAL if REGION is None else ROOT / REGION_CFG['elf']


def reference_sha256():
    return ORIGINAL_SHA256 if REGION is None else REGION_CFG['sha256']


def inventory_path():
    return ROOT / 'functions.csv' if REGION is None else ROOT / 'config/regions' / REGION.region / 'functions.csv'


def ledger_path():
    return ROOT / 'status/ledger.json' if REGION is None else ROOT / 'status' / REGION.region / 'ledger.json'


def copies_path():
    if REGION is None:
        return ROOT / 'config/inline_copies.json'
    return ROOT / 'config/regions' / REGION.region / 'inline_copies.json'


def region_key(row):
    """verify_all's results key of a region ledger row: its Japanese address, or REGION_KEY | region address."""
    return int(row['jp_address'], 0) if row.get('jp_address') else verify_all.REGION_KEY | int(row['address'], 0)


def region_bindings(unit, obj_path, out, evidence):
    """The unit's bindings at region addresses, derived as tools/verify_all.py --region checks the unit.

    They go through a JSON file exactly as verify_all hands them to tools/check.py."""
    pairs = [(JP_INVENTORY[a]['name'], a, REGION_MAP[a]) for a in unit['functions'] if a in JP_INVENTORY and a in REGION_MAP]
    derived, notes = verify_all.region_unit_bindings(unit, obj_path, pairs, REGION)
    if derived is None:
        return None
    path = out / 'region_bindings' / (verify_all.safe(unit['id']) + '.json')
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(derived, indent=1, sort_keys=True))
    evidence['region_bindings'] = dict(path=path.relative_to(out).as_posix(), notes=notes, sha256=digest(path.read_bytes()))
    return json.loads(path.read_text())


def digest(data):
    return hashlib.sha256(data).hexdigest()


def address_name(address):
    return 'dw2_addr_%08x' % address


def number(value):
    return int(value, 0) if isinstance(value, str) else int(value)


def make_fragment(code, relocations, address, flags):
    """Create ET_REL from compiled bytes and checked symbol/addend identities.

    Only relocation fields are cleared for RELA. In particular, this function
    never reads the reference instruction bytes or the checker's patched bytes.
    Symbols use a global address namespace so independently recovered statics
    cannot collide and cross-function calls can resolve to other linked inputs.
    """
    if not code or len(code) % 4 or address % 4 or not 0 <= address <= 0xffffffff:
        raise ValueError('fragment requires nonempty word-aligned code/address')
    payload = bytearray(code)
    symbols = [('', 0, 0, 0, 0), ('', 0, 0, 3, 1),
               (address_name(address), 0, len(code), 0x12, 1)]
    symbol_indices = {address: 2}
    relocation_data = bytearray()
    occupied = set()
    for record in relocations:
        offset = number(record['offset'])
        kind = RELOCATION_TYPES.get(record['type'])
        if kind is None:
            raise ValueError('unsupported relocation type: ' + record['type'])
        if offset < 0 or offset % 4 or offset + 4 > len(payload) or offset in occupied:
            raise ValueError('overlapping or out-of-bounds/unaligned relocation')
        occupied.add(offset)
        value = number(record['symbol_address'])
        addend = number(record['addend'])
        if not 0 <= value <= 0xffffffff or not -(1 << 31) <= addend < (1 << 31):
            raise ValueError('relocation symbol/addend out of range')
        if value not in symbol_indices:
            symbol_indices[value] = len(symbols)
            symbols.append((address_name(value), 0, 0, 0x10, 0))
        mask = 0xffffffff if kind == 2 else 0x03ffffff if kind == 4 else 0xffff
        word = struct.unpack_from('<I', payload, offset)[0]
        struct.pack_into('<I', payload, offset, word & ~mask)
        # The authoritative checker already verified the original LITERAL
        # instruction and literal bytes and included any input-GP adjustment.
        normalized_kind = 7 if kind == 8 else kind
        relocation_data += struct.pack('<IIi', offset, symbol_indices[value] << 8 | normalized_kind, addend)

    strings = bytearray(b'\0')
    symtab = bytearray()
    for name, value, size, info, index in symbols:
        name_offset = len(strings) if name else 0
        if name:
            strings += name.encode('ascii') + b'\0'
        symtab += struct.pack('<IIIBBH', name_offset, value, size, info, 0, index)
    section_names = ['', '.text', '.rela.text', '.reginfo', '.symtab', '.strtab', '.shstrtab']
    shstrings = bytearray(b'\0')
    name_offsets = [0]
    for name in section_names[1:]:
        name_offsets.append(len(shstrings))
        shstrings += name.encode('ascii') + b'\0'
    # type, flags, alignment, link, info, entry size, content
    sections = [(0, 0, 0, 0, 0, 0, b''),
                (1, 6, 4, 0, 0, 0, bytes(payload)),
                (4, 0, 4, 4, 1, 12, bytes(relocation_data)),
                (0x70000006, 2, 4, 0, 0, 24, bytes(24)),
                (2, 0, 4, 5, 2, 16, bytes(symtab)),
                (3, 0, 1, 0, 0, 0, bytes(strings)),
                (3, 0, 1, 0, 0, 0, bytes(shstrings))]
    output = bytearray(52)
    headers = []
    for index, (kind, section_flags, alignment, link, info, entry_size, content) in enumerate(sections):
        if index == 0:
            headers.append(bytes(40))
            continue
        output += bytes((-len(output)) % alignment)
        offset = len(output)
        output += content
        headers.append(struct.pack('<10I', name_offsets[index], kind, section_flags, 0,
                                   offset, len(content), link, info, alignment, entry_size))
    output += bytes((-len(output)) % 4)
    section_offset = len(output)
    output += b''.join(headers)
    struct.pack_into('<16sHHIIIIIHHHHHH', output, 0,
                     b'\x7fELF\x01\x01\x01' + bytes(9), 1, 8, 1, 0, 0,
                     section_offset, flags, 52, 0, 0, 40, len(sections), 6)
    return bytes(output)


DATA_SECTIONS = ('.data', '.rodata', '.sdata', '.lit4')


def make_data_fragment(payload, words, section, input_section=None):
    """ET_REL holding proven data bytes in one input section named like the original section.

    payload: the compiled bytes of a proven data piece (data_check.py or the function checker's owned
    data); words: [offset, value] for every R_MIPS_32 field the checker resolved. Each field is cleared
    and becomes an explicit-addend R_MIPS_32 against an absolute address symbol, so GNU ld writes it.
    """
    if not payload:
        raise ValueError('empty data fragment')
    data = bytearray(payload)
    symbols = [('', 0, 0, 0, 0), ('', 0, 0, 3, 1)]
    index = {}
    rela = bytearray()
    seen = set()
    for offset, value in words:
        if offset < 0 or offset + 4 > len(data) or offset in seen or not 0 <= value <= 0xffffffff:
            raise ValueError('invalid data relocation')
        seen.add(offset)
        if value not in index:
            index[value] = len(symbols)
            symbols.append((address_name(value), 0, 0, 0x10, 0))
        struct.pack_into('<I', data, offset, 0)
        rela += struct.pack('<IIi', offset, index[value] << 8 | 2, 0)
    strings = bytearray(b'\0')
    symtab = bytearray()
    for name, value, size, info, shndx in symbols:
        no = len(strings) if name else 0
        if name:
            strings += name.encode('ascii') + b'\0'
        symtab += struct.pack('<IIIBBH', no, value, size, info, 0, shndx)
    input_section = input_section or section
    names = ['', input_section, '.rela' + input_section, '.symtab', '.strtab', '.shstrtab']
    shstr = bytearray(b'\0')
    offs = [0]
    for name in names[1:]:
        offs.append(len(shstr))
        shstr += name.encode('ascii') + b'\0'
    flags = 3 if section in ('.data', '.sdata') else 2
    sections = [(0, 0, 0, 0, 0, 0, b''), (1, flags, 1, 0, 0, 0, bytes(data)), (4, 0, 4, 3, 1, 12, bytes(rela)),
                (2, 0, 4, 4, 2, 16, bytes(symtab)), (3, 0, 1, 0, 0, 0, bytes(strings)), (3, 0, 1, 0, 0, 0, bytes(shstr))]
    out = bytearray(52)
    headers = []
    for i, (kind, fl, align, link, info, ent, content) in enumerate(sections):
        if i == 0:
            headers.append(bytes(40))
            continue
        out += bytes((-len(out)) % align)
        headers.append(struct.pack('<10I', offs[i], kind, fl, 0, len(out), len(content), link, info, align, ent))
        out += content
    out += bytes((-len(out)) % 4)
    shoff = len(out)
    out += b''.join(headers)
    struct.pack_into('<16sHHIIIIIHHHHHH', out, 0, b'\x7fELF\x01\x01\x01' + bytes(9), 1, 8, 1, 0, 0,
                     shoff, 0x20920000, 52, 0, 0, 40, len(sections), 5)
    return bytes(out), sorted(index)


def original_section(ref, address):
    """Name of the reference's allocated file-backed section holding address (None if none)."""
    for i, sec in enumerate(ref.sections):
        if sec[1] == 1 and sec[2] & 2 and sec[3] <= address < sec[3] + sec[5]:
            return section_name(ref, i)
    return None


def data_pieces(results, out, ref):
    """Proven data pieces from the function units' owned data: dicts of address, section (the original
    section at that address), input (the object's section name), data, words, origin."""
    pieces = []
    for item in results:
        if item['error'] or not item.get('object'):
            continue
        obj = check.Elf(out / item['object'])
        for fn in item['functions']:
            for c in fn['checker'].get('owned_data', []):
                if c['status'] != 'MATCH' or c.get('object_nobits') or 'object_section_index' not in c:
                    continue
                address = int(c['original_address'], 16)
                orig = original_section(ref, address)
                if orig not in DATA_SECTIONS:
                    continue
                off = c['object_offset']
                raw = obj.section_bytes(c['object_section_index'])[off:off + c['size']]
                pieces.append(dict(address=address, section=orig, input=c['section'], data=raw,
                                   words=c.get('resolved_words', []), origin='function ' + fn['symbol']))
    return pieces


def data_source_pieces(out, jobs):
    """Proven data pieces from every src/**/_data.c (tools/data_check.py, freshly compiled)."""
    import data_check
    region = REGION.region if REGION is not None else 'jp'
    srcs = sorted((ROOT / 'src').rglob('_data.c'))

    def one(src):
        name = '__'.join(src.parent.relative_to(ROOT / 'src').parts)
        work = out / 'data' / name
        work.mkdir(parents=True, exist_ok=True)
        try:
            rep = data_check.check(src, region, work)
        except data_check.Fail as exc:
            return dict(unit=name, status='INVALID', error=str(exc)), []
        found = []
        if rep['status'] == 'MATCH':
            obj = check.Elf(Path(rep['object']))
            for sym in rep['symbols']:
                if sym['nobits']:
                    continue
                off = sym['object_offset']
                raw = obj.section_bytes(sym['object_section_index'])[off:off + sym['size']]
                found.append(dict(address=int(sym['address'], 16), section=sym['section'], data=raw,
                                  words=sym['resolved_words'], origin='data %s:%s' % (rep['tu'], sym['symbol'])))
                for a in sym.get('anonymous', []):
                    off = a['object_offset']
                    raw = obj.section_bytes(a['object_section_index'])[off:off + a['size']]
                    found.append(dict(address=int(a['address'], 16), section=a['section'], data=raw, words=[],
                                      origin='data %s:%s literal' % (rep['tu'], sym['symbol'])))
        return dict(unit=name, tu=rep['tu'], status=rep['status'], symbols=len(rep['symbols'])), found
    with concurrent.futures.ThreadPoolExecutor(max(1, jobs)) as pool:
        done = list(pool.map(one, srcs))
    return [d for d, f in done], [p for d, f in done for p in f]


def select_pieces(pieces):
    """Non-overlapping pieces, the larger first at an address. A piece inside an accepted one is a
    duplicate (its bytes were proven at the same addresses); a partial overlap is set aside."""
    accepted, dup, partial, trimmed = [], 0, 0, 0
    for p in sorted(pieces, key=lambda x: (x['address'], -len(x['data']))):
        p['size'] = len(p['data'])
        if accepted and p['address'] < accepted[-1]['address'] + accepted[-1]['size']:
            last = accepted[-1]
            end = last['address'] + last['size']
            if p['address'] + p['size'] <= end:
                dup += 1
                continue
            # Partial overlap: keep the proven tail beyond the accepted piece, unless a relocated word
            # straddles the cut.
            cut = end - p['address']
            if any(o < cut < o + 4 for o, v in p['words']):
                partial += 1
                continue
            p = dict(p, address=end, data=p['data'][cut:], words=[[o - cut, v] for o, v in p['words'] if o >= cut],
                     origin=p['origin'] + ' (tail)')
            p['size'] = len(p['data'])
            trimmed += 1
        accepted.append(p)
    return accepted, dup, partial, trimmed


def section_by_name(elf, name):
    for i, sec in enumerate(elf.sections):
        if section_name(elf, i) == name:
            return sec, elf.section_bytes(i) if sec[1] != 8 else b''
    raise ValueError('linked output lacks section ' + name)


def reference_file_offset(ref, address, size, executable=False):
    if type(address) is not int or type(size) is not int or address < 0 or size <= 0:
        raise ValueError('invalid address or size')
    matches = []
    for section in ref.sections:
        if section[1] != 1 or not section[2] & 2 or (executable and not section[2] & 4):
            continue
        if section[3] <= address and address + size <= section[3] + section[5]:
            offset = section[4] + address - section[3]
            if offset + size > len(ref.data):
                raise ValueError('reference section outside file')
            matches.append(offset)
    if len(matches) != 1:
        raise ValueError('range does not map to one allocated file-backed section')
    return matches[0]


def validate_spans(ref, spans):
    ordered = sorted(spans, key=lambda span: span['address'])
    end = -1
    for span in ordered:
        address, size, data = span['address'], span['size'], span['data']
        if len(data) != size:
            raise ValueError('linked function size differs from declared size')
        if address < end:
            raise ValueError('overlapping linked function ranges')
        offset = reference_file_offset(ref, address, size, executable=not span.get('data_section'))
        if data != ref.data[offset:offset + size]:
            raise ValueError('linked bytes differ at 0x%x (%s)' % (address, span.get('symbol', 'unknown')))
        end = address + size
    return ordered


def rebuild_image(ref, spans):
    output = bytearray(ref.data)
    for span in validate_spans(ref, spans):
        offset = reference_file_offset(ref, span['address'], span['size'], executable=not span.get('data_section'))
        output[offset:offset + span['size']] = span['data']
    return bytes(output)


def link_script(fragments, gp, entry, data_fragments=()):
    defined = {fragment['address'] for fragment in fragments}
    references = {address for fragment in list(fragments) + list(data_fragments) for address in fragment.get('references', [])}
    lines = ['/* Compiler-produced fragments; addresses grounded by tools/check.py. */',
             'OUTPUT_ARCH(mips)', '_gp = 0x%x;' % gp, 'ENTRY(%s)' % address_name(entry)]
    for fragment in list(fragments) + list(data_fragments):
        path = str(fragment['path']).replace('\\', '/')
        if any(char in path for char in '\n\r"'):
            raise ValueError('unsupported linker input path')
        lines.append('INPUT("%s")' % path)
    # Absolute bindings keep remaining dependencies at their original addresses.
    # Names of included functions are defined by their actual input fragments.
    for address in sorted(references - defined):
        lines.append('%s = 0x%x;' % (address_name(address), address))
    if entry not in defined and entry not in references:
        lines.append('%s = 0x%x;' % (address_name(entry), entry))
    lines.append('SECTIONS {')
    for fragment in sorted(fragments, key=lambda item: item['address']):
        address = fragment['address']
        path = str(fragment['path']).replace('\\', '/')
        if any(char in path for char in '\n\r"'):
            raise ValueError('unsupported linker input path')
        lines.append('  .text_%08x 0x%x : SUBALIGN(4) { KEEP("%s"(.text)) }' % (address, address, path))
        lines.append('  ASSERT(SIZEOF(.text_%08x) == %d, "function size changed")' % (address, fragment['size']))
    for fragment in data_fragments:
        address, path = fragment['address'], str(fragment['path']).replace('\\', '/')
        lines.append('  .d_%08x 0x%x : SUBALIGN(1) { KEEP("%s"(%s)) }' % (address, address, path,
                                                                          fragment.get('input') or fragment['section']))
        lines.append('  ASSERT(SIZEOF(.d_%08x) == %d, "data size changed")' % (address, fragment['size']))
    lines += ['  /DISCARD/ : { *(.reginfo) *(.MIPS.abiflags) *(.pdr) *(.comment) *(.gnu.attributes) }', '}']
    return '\n'.join(lines) + '\n'


def load_selection(args):
    inventory = {int(row['address'], 0): row for row in csv.DictReader(open(ROOT / 'functions.csv', encoding='utf-8'))}
    units, warnings = verify_all.load_legacy(ROOT / 'config/units.json', None)
    wave, warn = verify_all.load_wave(ROOT, inventory, region_name())
    units += wave
    warnings += warn
    sdk, warn = verify_all.load_sdk(ROOT / 'build/sdk_rebuild/results.json')
    units += sdk
    warnings += warn
    for unit in units:
        unit['id'] = unit['id'].replace('\\', '/')
    by_id = {unit['id']: unit for unit in units}
    if len(by_id) != len(units):
        raise ValueError('duplicate build unit identities')
    ledger = json.loads(ledger_path().read_text(encoding='utf-8'))['functions']
    selected = [row for row in ledger if row['state'] in verify_all.TIER_RANK]
    if args.address:
        requested = set(args.address)
        selected = [row for row in selected if int(row['address'], 0) in requested]
        if {int(row['address'], 0) for row in selected} != requested:
            raise ValueError('requested address is absent or not exact in the ledger')
    if args.group:
        selected = [row for row in selected if row['group'] in args.group]
    selected.sort(key=lambda row: int(row['address'], 0))
    if args.limit is not None:
        selected = selected[:args.limit]
    if not selected:
        raise ValueError('no exact functions selected')
    exclusions = json.loads((ROOT / 'config/excluded_matches.json').read_text(encoding='utf-8'))
    excluded = {number(address) for address in exclusions}
    grouped = {}
    for row in selected:
        if row['unit'] not in by_id:
            raise ValueError('selected source unit unavailable: ' + row['unit'])
        unit = by_id[row['unit']]
        if REGION is None:
            validate_selection_row(row, unit, excluded)
            owned = int(row['address'], 0) in unit['functions']
        else:   # region rows: exclusions and ownership by verify_all's key (the Japanese address)
            validate_selection_row(row, unit, excluded, region_key(row))
            owned = region_key(row) in verify_all.claimed(unit, REGION.region)
        if not owned:
            raise ValueError('ledger ownership differs from current unit: ' + row['symbol'])
        grouped.setdefault(row['unit'], (unit, []))[1].append(row)
    return selected, grouped, warnings


def validate_selection_row(row, unit, excluded, key=None):
    """Do not reuse stale acceptance or source-tier labels from an old ledger."""
    if (number(row['address']) if key is None else key) in excluded:
        raise ValueError('selected function is currently excluded: ' + row['symbol'])
    if unit['claim'] != 'exact':
        raise ValueError('selected source is no longer claimed exact: ' + row['symbol'])
    if unit['tier'] != row['state']:
        raise ValueError('selected source tier differs from ledger: ' + row['symbol'])


def load_copies(selected):
    """Header-inline copies (config/inline_copies.json) of selected functions, by namesake address.

    Each copy is a .mdebug procedure of the original that is not an inventory row: GCC emitted the
    same inline header function again in another unit. It is rebuilt from its namesake's source.
    """
    path = copies_path()
    if not path.is_file():
        return {}
    chosen = {number(row['address']) for row in selected}
    names = {number(row['address']): row['symbol'] for row in selected}
    copies = {}
    for entry in json.loads(path.read_text(encoding='utf-8'))['copies']:
        namesake = number(entry['namesake'])
        if namesake not in chosen:
            continue
        if entry['name'] != names[namesake]:
            raise ValueError('inline copy %s names %s, namesake is %s' % (entry['address'], entry['name'], names[namesake]))
        copies.setdefault(namesake, []).append(entry)
    return copies


def merged_bindings(base, override, one_way=False):
    merged = {key: dict(value) for key, value in (base or {}).items()}
    for key, value in (override or {}).items():
        merged.setdefault(key, {}).update(value)
    if one_way:   # region runs: an override binds a section one way, as a sidecar "bindings_<region>" does
        override = override or {}
        for mine, other in (('section_ranges', 'sections'), ('sections', 'section_ranges')):
            for name in override.get(mine) or {}:
                if name not in (override.get(other) or {}) and isinstance(merged.get(other), dict):
                    merged[other].pop(name, None)
    return merged


def compare_copy(ref, obj, symbol, address, bindings, asm=None):
    """check.compare for a copy: the original has no symtab entry there, only its .mdebug procedure.

    The extent is the compiled function's size at the copy's address in the original's executable
    section; relocations and owned data are checked exactly as check.compare does.
    """
    candidate = obj.symbol(symbol)
    hosts = [i for i, s in enumerate(ref.sections) if s[1] == 1 and s[2] & 4 and s[3] <= address
             and address + candidate['size'] <= s[3] + s[5]]
    if len(hosts) != 1:
        raise ValueError('inline copy 0x%x is not inside one executable section' % address)
    section = ref.sections[hosts[0]]
    offset = address - section[3]
    target = dict(value=address, size=candidate['size'], section=hosts[0], offset=offset,
                  data=ref.section_bytes(hosts[0])[offset:offset + candidate['size']])
    data, relocations = relocate_function(ref, obj, target, candidate, symbol, bindings, asm)
    checks = verify_owned_data(ref, obj, target, candidate, symbol, bindings, asm)
    exact = data == target['data'] and all(row['status'] == 'MATCH' for row in checks)
    report = dict(status='MATCH' if exact else 'MISMATCH', symbol=symbol, original_address=hex(address),
                  original_size=len(target['data']), compiled_size=len(data), relocations=relocations,
                  relocation_count=len(relocations), inline_copy=True)
    if checks:
        report['owned_data'] = checks
    return candidate, report


def unit_inputs(unit):
    paths = [Path(unit['source'])]
    if unit.get('bindings'):
        paths.append(Path(unit['bindings']))
    if unit.get('sidecar'):
        paths.append(ROOT / unit['sidecar'])
    return {str(path.relative_to(ROOT)): digest(path.read_bytes()) for path in paths}


def compile_unit(unit, rows, out, copies=None):
    copies = copies or {}
    evidence = dict(id=unit['id'], functions=[], error=None)
    try:
        evidence['inputs'] = unit_inputs(unit)
        obj_path, error = verify_all.build(unit, out)
        if error:
            raise ValueError(error)
        evidence['object'] = obj_path.relative_to(out).as_posix()
        evidence['object_sha256'] = digest(obj_path.read_bytes())
        obj = check.Elf(obj_path)
        if REGION is None:
            bindings = json.loads(Path(unit['bindings']).read_text()) if unit.get('bindings') else None
        else:
            bindings = region_bindings(unit, obj_path, out, evidence)
        # The kept assembly (verify_all.build: units whose bindings use section_ranges), parsed once.
        asm = verify_all.asm_args(obj_path, bindings)
        asm = asm_alignments(Path(asm[1]).read_text(errors='replace')) if asm else None
        if asm is not None:
            evidence['asm_sha256'] = digest(obj_path.with_suffix('.s').read_bytes())
        for row in rows:
            address = int(row['address'], 0)
            code, report = check.compare(reference_path(), obj_path, row['symbol'], None,
                                         original_address=address, relocate=True, bindings=bindings, asm=asm)
            if code != 0 or report['status'] != 'MATCH':
                raise ValueError('fresh checker rejected %s: %s' % (row['symbol'], json.dumps(report)))
            candidate = obj.symbol(row['symbol'])
            if candidate['size'] != row['size']:
                raise ValueError('ledger size differs from current compiler output')
            fragment = make_fragment(candidate['data'], report.get('relocations', []), address, obj.flags)
            path = out / 'fragments' / ('%08x.o' % address)
            path.write_bytes(fragment)
            evidence['functions'].append(dict(address=address, size=row['size'], symbol=row['symbol'],
                tier=row['state'], source=Path(unit['source']).relative_to(ROOT).as_posix(),
                path=path.relative_to(out).as_posix(), checker=report,
                fragment_sha256=digest(fragment), compiled_bytes_sha256=digest(candidate['data']),
                references=sorted({number(item['symbol_address']) for item in report.get('relocations', [])})))
            ref = None
            for entry in copies.get(address, []):
                ref = ref or check.Elf(reference_path())
                at = number(entry['address'])
                _, copy_report = compare_copy(ref, obj, row['symbol'], at,
                                              merged_bindings(bindings, entry.get('bindings'), REGION is not None), asm)
                if copy_report['status'] != 'MATCH':
                    raise ValueError('fresh checker rejected inline copy %s of %s: %s'
                                     % (entry['address'], row['symbol'], json.dumps(copy_report)))
                fragment = make_fragment(candidate['data'], copy_report.get('relocations', []), at, obj.flags)
                path = out / 'fragments' / ('%08x.o' % at)
                path.write_bytes(fragment)
                evidence['functions'].append(dict(address=at, size=row['size'], symbol=row['symbol'],
                    tier='inline-copy', copy_of=hex(address), source=Path(unit['source']).relative_to(ROOT).as_posix(),
                    path=path.relative_to(out).as_posix(), checker=copy_report,
                    fragment_sha256=digest(fragment), compiled_bytes_sha256=digest(candidate['data']),
                    references=sorted({number(item['symbol_address']) for item in copy_report.get('relocations', [])})))
        if unit_inputs(unit) != evidence['inputs']:
            raise ValueError('source inputs changed during compilation')
    except Exception as exc:
        evidence['error'] = str(exc)
        evidence['functions'] = []
    return evidence


def shared_inputs():
    paths = [ROOT / 'functions.csv', ROOT / 'config/units.json', ROOT / 'config/excluded_matches.json',
             ROOT / 'status/ledger.json', ROOT / 'tools/ee-gcc/compile.py']
    if (ROOT / 'config/inline_copies.json').is_file():
        paths.append(ROOT / 'config/inline_copies.json')
    paths += sorted((ROOT / 'include').rglob('*.h'))
    paths += [ROOT / 'tools' / name for name in ('cc.py', 'check.py', 'mips_reloc.py', 'data_verify.py', 'verify_all.py', 'link_build.py')]
    # Data stage inputs (--data): the data checker, its inventory and every data source.
    paths += [ROOT / 'tools' / name for name in ('data_check.py', 'data_units.py', 'mdebug.py')]
    paths += [p for p in (ROOT / 'config/data_inventory.json',) if p.is_file()]
    paths += sorted((ROOT / 'src').rglob('_data.*'))
    if REGION is not None:
        paths += [ROOT / 'config/regions' / REGION.region / name for name in ('region.json', 'functions.csv')]
        paths += [ledger_path(), ROOT / 'tools/region.py']
        if copies_path().is_file():
            paths.append(copies_path())
    return {path.relative_to(ROOT).as_posix(): digest(path.read_bytes()) for path in paths}


def execute(args, cwd, log_path):
    result = subprocess.run([str(arg) for arg in args], cwd=cwd, capture_output=True, text=True)
    log_path.write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        raise ValueError('command failed (%d); see %s' % (result.returncode, log_path))
    return result.stdout


def run(args, out, report):
    start = time.monotonic()
    if getattr(args, 'region', None):
        set_region(args.region)
        report.update(region=REGION.region, reference=REGION_CFG['elf'])
    ref = check.Elf(reference_path())
    if digest(ref.data) != reference_sha256():
        raise ValueError('reference SHA-256 is not the Japanese SLPM_620.05 target' if REGION is None else
                         'reference SHA-256 differs from config/regions/%s/region.json' % REGION.region)
    initial = shared_inputs()
    if getattr(args, 'data', False):
        import data_verify
        data_verify.REPORT_SOURCES = True   # owned-data results also name their object bytes
    selected, grouped, warnings = load_selection(args)
    copies = {} if args.no_inline_copies else load_copies(selected)
    report.update(selected_inline_copies=sum(len(items) for items in copies.values()))
    report.update(original_sha256=reference_sha256(), selected_functions=len(selected), selected_units=len(grouped),
                  source_inputs=initial, warnings=warnings, full_source_decompilation=False,
                  method='fresh source -> checked ET_REL fragments -> GNU ld -> verified original-layout integration')
    (out / 'plan.json').write_text(json.dumps({'functions': selected, 'units': list(grouped), 'warnings': warnings}, indent=2) + '\n')
    if args.plan:
        report['status'] = 'planned'
        return
    (out / 'fragments').mkdir()
    results = []
    with concurrent.futures.ThreadPoolExecutor(max(1, min(args.jobs, 3))) as pool:
        futures = [pool.submit(compile_unit, unit, rows, out, copies) for unit, rows in grouped.values()]
        for index, future in enumerate(concurrent.futures.as_completed(futures), 1):
            results.append(future.result())
            if index % 100 == 0 or index == len(futures):
                print('Freshly compiled and checked %d/%d units (%.1fs)' % (index, len(futures), time.monotonic() - start), flush=True)
    results.sort(key=lambda item: item['id'])
    (out / 'objects.json').write_text(json.dumps(results, indent=2) + '\n')
    failures = [dict(unit=item['id'], error=item['error']) for item in results if item['error']]
    report['failed_units'] = failures
    if failures and not args.allow_partial:
        raise ValueError('%d source units failed fresh verification; see objects.json' % len(failures))
    fragments = sorted([fragment for item in results for fragment in item['functions']], key=lambda item: item['address'])
    if not fragments:
        raise ValueError('no source functions passed verification')
    # Reject conflicting ownership before passing anything to the linker.
    end = -1
    for fragment in fragments:
        if fragment['address'] < end:
            raise ValueError('overlapping source function ownership')
        end = fragment['address'] + fragment['size']
    data_fragments = []
    if args.data:
        # Data stage: proven data pieces (function objects' owned data and src/**/_data.c) linked at their
        # original addresses by GNU ld, like the functions.
        pieces = data_pieces(results, out, ref)
        units, source_pieces = data_source_pieces(out, args.jobs)
        for piece in source_pieces:      # a literal may sit in another section than its object section's name
            piece['input'] = piece['section']
            piece['section'] = original_section(ref, piece['address'])
        source_pieces = [piece for piece in source_pieces if piece['section'] in DATA_SECTIONS]
        bad = [u for u in units if u['status'] != 'MATCH']
        report['data_units'] = dict(total=len(units), exact=len(units) - len(bad), failed=bad)
        if bad and not args.allow_partial:
            raise ValueError('%d data units failed fresh verification; see report.json' % len(bad))
        accepted, duplicates, partial, trimmed = select_pieces(pieces + source_pieces)
        report['data_pieces'] = dict(from_functions=len(pieces), from_data_sources=len(source_pieces),
                                     linked=len(accepted), duplicates=duplicates, overlaps_trimmed=trimmed,
                                     partial_overlaps_set_aside=partial)
        (out / 'data_fragments').mkdir()
        for piece in accepted:
            blob, refs = make_data_fragment(piece['data'], piece['words'], piece['section'], piece.get('input'))
            path = out / 'data_fragments' / ('%08x.o' % piece['address'])
            path.write_bytes(blob)
            data_fragments.append(dict(address=piece['address'], size=piece['size'], section=piece['section'],
                                       input=piece.get('input') or piece['section'],
                                       path=path, references=refs, origin=piece['origin']))
    gp = reference_value(ref, all_symbols(ref), name='_gp')
    (out / 'functions.ld').write_text(link_script(fragments, gp, ref.entry, data_fragments), encoding='utf-8')
    wrapper = ROOT / 'tools/mips-binutils/run.py'
    execute([sys.executable, wrapper, 'ld', '--version'], out, out / 'linker_version.txt')
    # Inputs are in the script so the command line does not exceed Windows/SSH
    # limits when thousands of function objects are linked.
    command = [sys.executable, wrapper, 'ld', '-EL', '--no-undefined', '--fatal-warnings',
               '-T', 'functions.ld', '-Map', 'linked.map', '-o', 'linked_functions.elf']
    if data_fragments:
        # Code and writable data share one load segment in this fragment ELF (it is never loaded; only its
        # section bytes are used), so the RWX segment warning is not a defect here.
        command.insert(command.index('--fatal-warnings'), '--no-warn-rwx-segments')
    report['link_command'] = [str(item) for item in command]
    execute(command, out, out / 'linker.log')
    linked_path = out / 'linked_functions.elf'
    linked = check.Elf(linked_path)
    spans = []
    for fragment in fragments:
        symbol = linked.symbol(address_name(fragment['address']), fragment['address'])
        if symbol['size'] != fragment['size']:
            raise ValueError('GNU ld changed function symbol size')
        spans.append(dict(address=fragment['address'], size=fragment['size'], data=symbol['data'], symbol=fragment['symbol'],
                          copy_of=fragment.get('copy_of')))
    for fragment in data_fragments:
        sec, raw = section_by_name(linked, '.d_%08x' % fragment['address'])
        if sec[3] != fragment['address'] or len(raw) != fragment['size']:
            raise ValueError('GNU ld moved or resized data at 0x%x' % fragment['address'])
        spans.append(dict(address=fragment['address'], size=fragment['size'], data=raw, symbol=fragment['origin'],
                          data_section=fragment['section']))
    image = rebuild_image(ref, spans)
    if shared_inputs() != initial or digest(reference_path().read_bytes()) != reference_sha256():
        raise ValueError('shared inputs/reference changed during build')
    for item in results:
        if item['error']:
            continue
        unit = grouped[item['id']][0]
        if unit_inputs(unit) != item['inputs']:
            raise ValueError('source inputs changed after compilation: ' + item['id'])
    if image != ref.data:
        raise ValueError('reconstructed executable differs from reference')
    output_name = reference_path().name
    target = out / output_name
    target.write_bytes(image)
    by_tier = {tier: {'functions': 0, 'bytes': 0} for tier in verify_all.TIER_RANK}
    copy_fragments = [fragment for fragment in fragments if fragment['tier'] == 'inline-copy']
    fragments = [fragment for fragment in fragments if fragment['tier'] != 'inline-copy']
    for fragment in fragments:
        by_tier[fragment['tier']]['functions'] += 1
        by_tier[fragment['tier']]['bytes'] += fragment['size']
    linked_bytes = sum(fragment['size'] for fragment in fragments)
    copy_bytes = sum(fragment['size'] for fragment in copy_fragments)
    total_function_bytes = sum(int(row['size']) for row in csv.DictReader(open(inventory_path(), encoding='utf-8')))
    layout = []
    cursor = 0
    for span in sorted(spans, key=lambda row: reference_file_offset(ref, row['address'], row['size'], not row.get('data_section'))):
        offset = reference_file_offset(ref, span['address'], span['size'], not span.get('data_section'))
        if offset > cursor:
            layout.append(dict(offset=cursor, size=offset - cursor, origin='retained_reference'))
        layout.append(dict(offset=offset, size=span['size'], address=hex(span['address']),
                           symbol=span['symbol'], origin='gnu_linked_source' if not span.get('data_section') else 'gnu_linked_data_source',
                           **({'copy_of': span['copy_of']} if span.get('copy_of') else {})))
        cursor = offset + span['size']
    if cursor < len(image):
        layout.append(dict(offset=cursor, size=len(image) - cursor, origin='retained_reference'))
    (out / 'layout.json').write_text(json.dumps(layout, indent=2) + '\n')
    report.update(status='partial' if failures else 'verified', executable_matches=True,
        linked_functions=len(fragments), linked_function_bytes=linked_bytes,
        linked_function_bytes_percent=round(100 * linked_bytes / total_function_bytes, 6), tiers=by_tier,
        inline_copies=dict(functions=len(copy_fragments), bytes=copy_bytes,
                           note='header-inline copies of linked functions (%s); not inventory rows'
                                % copies_path().relative_to(ROOT).as_posix()),
        original_bytes=len(ref.data),
        retained_reference_bytes=len(ref.data) - linked_bytes - copy_bytes - sum(f['size'] for f in data_fragments),
        retained_function_bytes=total_function_bytes - linked_bytes,
        source_owned_data=('linked from proven data pieces (--data); see data_sections' if args.data else
                           'checked by existing checker, retained from reference in this stage'),
        linked_elf_sha256=digest(linked_path.read_bytes()), rebuilt_sha256=digest(image),
        output=output_name, linkage_output='linked_functions.elf',
        seconds=round(time.monotonic() - start, 2))
    if args.data:
        per = {}
        for name in DATA_SECTIONS:
            index = next(i for i in range(len(ref.sections)) if section_name(ref, i) == name)
            sec = ref.sections[index]
            raw = ref.section_bytes(index)
            have = bytearray(sec[5])
            for fragment in data_fragments:
                if fragment['section'] == name:
                    have[fragment['address'] - sec[3]:fragment['address'] - sec[3] + fragment['size']] = b'\x01' * fragment['size']
            left = [i for i in range(sec[5]) if not have[i]]
            per[name] = dict(size=sec[5], linked_from_source=sec[5] - len(left), retained=len(left),
                             retained_nonzero=sum(1 for i in left if raw[i]))
        report['data_sections'] = per


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', type=Path, required=True, help='New or empty local output directory')
    parser.add_argument('--jobs', type=int, default=2)
    parser.add_argument('--address', action='append', type=lambda value: int(value, 0))
    parser.add_argument('--group', action='append', choices=['game_c', 'game_cpp', 'library'])
    parser.add_argument('--limit', type=int)
    parser.add_argument('--plan', action='store_true', help='Resolve source selection without compiling')
    parser.add_argument('--allow-partial', action='store_true', help='Explicitly retain reference code for failed units; report partial and exit 1')
    parser.add_argument('--region', help='link a region executable (config/regions/<region>, e.g. us); '
                        '--address then takes region addresses. Default: Japan (SLPM_620.05)')
    parser.add_argument('--data', action='store_true',
                        help='also link proven data (owned data of the function objects and src/**/_data.c) into '
                             '.data/.rodata/.sdata/.lit4; report retained bytes per section')
    parser.add_argument('--no-inline-copies', action='store_true',
                        help='Retain the original bytes of header-inline copies (config/inline_copies.json, or the region\'s)')
    args = parser.parse_args(argv)
    out = args.out.resolve()
    if args.limit is not None and args.limit <= 0:
        parser.error('--limit must be positive')
    if out.exists() and (not out.is_dir() or any(out.iterdir())):
        parser.error('--out must be new or empty; previous results are never overwritten')
    if out == ROOT or out.is_relative_to(ROOT / 'inputs') or out.is_relative_to(ROOT / 'src'):
        parser.error('output must not replace reference inputs or source files')
    out.mkdir(parents=True, exist_ok=True)
    report = dict(status='building', executable_matches=False, full_source_decompilation=False)
    path = out / 'report.json'
    path.write_text(json.dumps(report) + '\n')
    try:
        run(args, out, report)
    except Exception as exc:
        report.update(status='failed', executable_matches=False, error=str(exc))
    path.write_text(json.dumps(report, indent=2) + '\n', encoding='utf-8')
    print(json.dumps({key: report[key] for key in ('status', 'linked_functions', 'linked_function_bytes',
          'linked_function_bytes_percent', 'executable_matches', 'rebuilt_sha256', 'error') if key in report}, indent=2))
    return 0 if report['status'] in ('planned', 'verified') else 1


if __name__ == '__main__':
    raise SystemExit(main())
