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


def build(elf_path, inventory_path):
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
            if hex(a) in OVERRIDES:
                entry['bindings'] = OVERRIDES[hex(a)]
            copies.append(entry)
    copies.sort(key=lambda c: int(c['address'], 16))
    unknown = set(OVERRIDES) - {c['address'] for c in copies}
    if unknown:
        raise SystemExit('overrides for non-copies: ' + ', '.join(sorted(unknown)))
    return dict(source='inputs/extracted/SLPM_620.05 .mdebug procedures not in functions.csv',
                count=len(copies), copies=copies)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--elf', default=ROOT / 'inputs/extracted/SLPM_620.05')
    ap.add_argument('--inventory', default=ROOT / 'functions.csv')
    ap.add_argument('--out', default=ROOT / 'config/inline_copies.json')
    a = ap.parse_args()
    result = build(a.elf, a.inventory)
    Path(a.out).write_bytes((json.dumps(result, indent=1) + '\n').encode())
    print('%d inline copies -> %s' % (result['count'], a.out))


if __name__ == '__main__':
    main()
