#!/usr/bin/env python3
"""List the original's header-inline function copies for the link stage.

GCC 2.9 emits a static copy of an inline header function (PtrArray.hpp templates,
CTexture destructors, CMatrix helpers, type-info functions) in every C++ unit that
needs one out of line. The original's .mdebug has one stProc per copy, but the
symtab and functions.csv list only one function per name. The other copies are
not inventory rows: they are the same source as their inventoried namesake, so
the link stage compiles the namesake's unit once and checks the compiled function
again at each copy's original address (tools/link_build.py).

Writes config/inline_copies.json: every .mdebug text procedure whose address is
not in functions.csv, with its name, file descriptor and the address of the
unique same-named inventory row. Read-only on inputs. Explicit per-copy bindings
(OVERRIDES) are kept here because they are grounded by hand: each names the
original location of copy-owned data that differs from the namesake's.

    python3 -B tools/inline_copies.py --region us

does the same for a region executable (config/regions/<region>/region.json) against its inventory
config/regions/<region>/functions.csv, with that region's REGION_OVERRIDES, and writes
config/regions/<region>/inline_copies.json (region addresses; tools/link_build.py --region).
"""
import argparse
import csv
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import mdebug  # noqa: E402

# 0x2f2db0 __tf7CCamera (Camera.h copy in 174_Camera's unit): its type-name literal "7CCamera" is
# that unit's own .rodata literal at 0x3b6e48 (lui 0x3b / addiu 0x6e48 in the original); the
# namesake at 0x2c9078 uses 0x3b3658 (.rodata + 0xcd58). .rodata starts at 0x3a6900.
OVERRIDES = {
    '0x2f2db0': {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x10548'}}},
}
# The same copies in a region executable, at its addresses. US: the __tf7CCamera copy is at 0x2f7450; its
# "7CCamera" literal is 0x3dd338 (lui 0x3e / addiu -0x2cc8), .rodata + 0x11938 (.rodata starts at 0x3cba00);
# the namesake at 0x2cd710 uses 0x3d9b48 (.rodata + 0xe148).
REGION_OVERRIDES = {
    'us': {'0x2f7450': {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x11938'}}}},
    # the same literal (the 24th "7CCamera" string of .rodata in every build, JP .rodata + 0x10548)
    'eu': {'0x2f7b30': {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x11978'}}}},
    'fr': {'0x2f7db0': {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x12e38'}}}},
    'de': {'0x2f7cd0': {'sections': {'.rodata': {'section': '.rodata', 'offset': '0x12d68'}}}},
}


def build(elf_path, inventory_path, overrides=OVERRIDES,
          source='inputs/extracted/SLPM_620.05 .mdebug procedures not in functions.csv'):
    elf = Path(elf_path).read_bytes()
    rows = list(csv.DictReader(open(inventory_path, encoding='utf-8')))
    inventory = {int(r['address'], 16) for r in rows}
    by_name = {}
    for r in rows:
        by_name.setdefault(r['name'], []).append(int(r['address'], 16))
    copies = []
    seen = set()
    for f in mdebug.decode(elf):
        for p in f['procs']:
            a = p['address']
            if a in inventory or a in seen:
                continue
            seen.add(a)
            names = by_name.get(p['name'], [])
            if len(names) != 1:
                raise SystemExit('copy %#x %s: %d inventory rows of that name' % (a, p['name'], len(names)))
            entry = dict(address=hex(a), name=p['name'], fd=f['fd'], file=f['file'].split('/')[-1],
                         namesake=hex(names[0]))
            if hex(a) in overrides:
                entry['bindings'] = overrides[hex(a)]
            copies.append(entry)
    copies.sort(key=lambda c: int(c['address'], 16))
    unknown = set(overrides) - {c['address'] for c in copies}
    if unknown:
        raise SystemExit('overrides for non-copies: ' + ', '.join(sorted(unknown)))
    return dict(source=source, count=len(copies), copies=copies)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--region', help='a region executable (config/regions/<region>); default: Japan')
    ap.add_argument('--elf', help='executable to read (default: SLPM_620.05, or the region executable)')
    ap.add_argument('--inventory')
    ap.add_argument('--out')
    a = ap.parse_args()
    if a.region:
        cfg = json.loads((ROOT / 'config/regions' / a.region / 'region.json').read_text())
        rel = 'config/regions/%s/functions.csv' % a.region
        a.elf = a.elf or ROOT / cfg['elf']
        a.inventory = a.inventory or ROOT / rel
        a.out = a.out or ROOT / 'config/regions' / a.region / 'inline_copies.json'
        result = build(a.elf, a.inventory, REGION_OVERRIDES.get(a.region, {}),
                       '%s .mdebug procedures not in %s' % (cfg['elf'], rel))
    else:
        a.elf = a.elf or ROOT / 'inputs/extracted/SLPM_620.05'
        a.inventory = a.inventory or ROOT / 'functions.csv'
        a.out = a.out or ROOT / 'config/inline_copies.json'
        result = build(a.elf, a.inventory)
    Path(a.out).write_bytes((json.dumps(result, indent=1) + '\n').encode())
    print('%d inline copies -> %s' % (result['count'], a.out))


if __name__ == '__main__':
    main()
