#!/usr/bin/env python3
"""Decode the ECOFF .mdebug section of the original ELF into a translation-unit map.

Writes config/tu_map.json: one entry per original file descriptor that owns code, with its
functions (from stProc/stStaticProc symbols) and file-local data symbols. Read-only on inputs.
"""
import argparse, csv, json, struct
from pathlib import Path

HDR = ('magic vstamp ilineMax cbLine cbLineOffset idnMax cbDnOffset ipdMax cbPdOffset isymMax '
       'cbSymOffset ioptMax cbOptOffset iauxMax cbAuxOffset issMax cbSsOffset issExtMax cbSsExtOffset '
       'ifdMax cbFdOffset crfd cbRfdOffset iextMax cbExtOffset').split()
ST = {0: 'nil', 1: 'global', 2: 'static', 3: 'param', 4: 'local', 5: 'label', 6: 'proc', 7: 'block',
      8: 'end', 9: 'member', 10: 'typedef', 11: 'file', 14: 'staticproc', 15: 'constant'}
SC = {1: 'text', 2: 'data', 3: 'bss', 4: 'register', 5: 'abs', 6: 'undefined', 13: 'sdata', 14: 'sbss',
      15: 'rdata', 17: 'common', 18: 'scommon'}


def section(elf, name):
    shoff, = struct.unpack_from('<I', elf, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', elf, 0x2e)
    def sh(i): return struct.unpack_from('<10I', elf, shoff + i * shentsize)
    strtab = sh(shstrndx)
    for i in range(shnum):
        s = sh(i)
        end = elf.index(b'\0', strtab[4] + s[0])
        if elf[strtab[4] + s[0]:end].decode() == name:
            return s[4], s[5]
    raise SystemExit('no section ' + name)


def decode(elf):
    off, _ = section(elf, '.mdebug')
    h = dict(zip(HDR, struct.unpack_from('<HH23I', elf, off)))
    if h['magic'] != 0x7009:
        raise SystemExit('unexpected .mdebug magic %#x' % h['magic'])
    def cstr(o):
        return elf[o:elf.index(b'\0', o)].decode('latin1')
    files = []
    for i in range(h['ifdMax']):
        (adr, rss, issBase, cbSs, isymBase, csym, ilineBase, cline, ioptBase, copt, ipdFirst, cpd,
         iauxBase, caux, rfdBase, crfd, bits, cbLineOffset, cbLine) = struct.unpack_from(
            '<IiiiiiiiiiHHiiiiIII', elf, h['cbFdOffset'] + 72 * i)
        name = cstr(h['cbSsOffset'] + issBase + rss) if rss >= 0 else ''
        procs, data = [], []
        for j in range(csym):
            iss, value, b = struct.unpack_from('<iII', elf, h['cbSymOffset'] + 12 * (isymBase + j))
            st, sc = b & 63, (b >> 6) & 31
            sym = cstr(h['cbSsOffset'] + issBase + iss) if iss >= 0 else ''
            if ST.get(st) in ('proc', 'staticproc') and SC.get(sc) == 'text':
                procs.append({'name': sym, 'address': value, 'static': st == 14})
            elif ST.get(st) in ('static', 'global') and SC.get(sc) in ('data', 'bss', 'sdata', 'sbss', 'rdata', 'common', 'scommon'):
                data.append({'name': sym, 'address': value, 'class': SC[sc]})
        files.append({'fd': i, 'file': name, 'address': adr, 'procs': procs, 'data': data})
    return files


def group(name, address):
    if name.startswith('/home/asuzuki/act3/sc/'):
        return 'game_c'
    library = ('newlib' in name or '/gcc' in name or name.endswith('.s') or name.startswith(('/tmp/', '/usr/')))
    if library or address >= 0x2fc6d0:
        return 'library'
    return 'game_cpp'


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=Path(__file__).resolve().parents[1])
    a = ap.parse_args()
    root = a.root
    elf = (root / 'inputs/extracted/SLPM_620.05').read_bytes()
    inventory = {int(r['address'], 0): r for r in csv.DictReader((root / 'functions.csv').open())}
    files = decode(elf)
    owner, units = {}, []
    for f in files:
        funcs = []
        for p in f['procs']:
            r = inventory.get(p['address'])
            if r is None or r['name'] != p['name']:
                continue
            if p['address'] in owner and owner[p['address']] != f['fd']:
                raise SystemExit('function %#x claimed by two file descriptors' % p['address'])
            owner[p['address']] = f['fd']
            funcs.append({'name': p['name'], 'address': '%#x' % p['address'], 'size': int(r['size']), 'static': p['static']})
        if not funcs:
            continue
        funcs.sort(key=lambda x: int(x['address'], 16))
        short = f['file'].split('/')[-1]
        units.append({'tu': '%03d_%s' % (len(units), short), 'fd': f['fd'], 'file': f['file'], 'group': group(f['file'], int(funcs[0]['address'], 16)),
                      'start': funcs[0]['address'], 'functions': funcs,
                      'data': [{'name': d['name'], 'address': '%#x' % d['address'], 'class': d['class']} for d in f['data']]})
    # Functions without a procedure symbol (17 header-emitted copies of the variadic Trace stub)
    # go to the unit whose preceding mapped function is closest, marked as address-based.
    by_start = sorted((int(f['address'], 16), u) for u in units for f in u['functions'])
    for address in sorted(set(inventory) - set(owner)):
        before = [u for start, u in by_start if start < address]
        if not before:
            continue
        unit = before[-1]
        r = inventory[address]
        unit['functions'].append({'name': r['name'], 'address': '%#x' % address, 'size': int(r['size']), 'static': True, 'mapped_by': 'address'})
        unit['functions'].sort(key=lambda x: int(x['address'], 16))
        owner[address] = unit['fd']
    missing = sorted(set(inventory) - set(owner))
    out ={'source': 'inputs/extracted/SLPM_620.05 .mdebug', 'units': units, 'unmapped_functions': ['%#x' % a for a in missing]}
    (root / 'config').mkdir(exist_ok=True)
    (root / 'config/tu_map.json').write_text(json.dumps(out, indent=1) + '\n')
    groups = {}
    for u in units:
        g = groups.setdefault(u['group'], [0, 0, 0])
        g[0] += 1; g[1] += len(u['functions']); g[2] += sum(x['size'] for x in u['functions'])
    print(json.dumps({'translation_units': len(units), 'mapped_functions': len(owner), 'inventory': len(inventory),
                      'unmapped': len(missing), 'groups': groups}))


if __name__ == '__main__':
    main()
