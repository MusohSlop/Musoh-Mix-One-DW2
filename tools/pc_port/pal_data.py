#!/usr/bin/env python3
"""PC port: data of a European release that is the US game's data rescaled for 50 Hz.

    python tools/pc_port/pal_data.py [--region eu] [--min 1] [--json FILE]

Every named data symbol the US and the region both have with the same size is compared word by word (and, where
the words do not line up, as 16-bit and 8-bit values). A differing value that is the US value at 5/6 (a frame
count) or at 6/5 (a speed or step), as an integer or as a float, is a timing value; the symbols holding any are
listed with how many of their differences are of that kind. A symbol whose differences are all of that kind is
the US table rescaled; one with other differences too is the release's own table (text, sectors, screen rows)
with times in it and needs reading. Reads inputs/extracted and the data inventories; stdlib only.
"""
import argparse, json, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import data_units as du      # noqa: E402


def ratio_kind(a, b):
    """a: the region's value, b: the US value (numbers). 'count' for 5/6, 'speed' for 6/5, None otherwise."""
    if not b or not a or a == b:
        return None
    r = a / b
    if abs(r - 5 / 6) < 0.004 or (abs(b) < 400 and abs(a - b * 5 / 6) <= 0.9 and abs(b) >= 6):
        return 'count'
    if abs(r - 1.2) < 0.004 or (abs(b) < 400 and abs(a - b * 1.2) <= 0.9 and abs(b) >= 5):
        return 'speed'
    return None


def as_float(w):
    f = struct.unpack('<f', struct.pack('<I', w))[0]
    return f if 1e-4 < abs(f) < 1e7 else None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--region', default='eu')
    ap.add_argument('--min', type=int, default=1)
    ap.add_argument('--json')
    a = ap.parse_args()
    us_img, us_rows = du.inventory('us')
    r_img, r_rows = du.inventory(a.region)
    us = {(x['tu'], x['name']): x for x in us_rows if x['section'] in ('.data', '.rodata', '.sdata')}
    found = []
    for x in r_rows:
        y = us.get((x['tu'], x['name']))
        if x['section'] not in ('.data', '.rodata', '.sdata') or not y or y['size'] != x['size'] or x['size'] < 2:
            continue
        ra, ua = r_img.read(x['address'], x['size']), us_img.read(y['address'], y['size'])
        if ra == ua:
            continue
        n = x['size'] // 4
        diffs = timing = 0
        where = []
        rw, uw = struct.unpack('<%dI' % n, ra[:4 * n]), struct.unpack('<%dI' % n, ua[:4 * n])
        for k, (p, q) in enumerate(zip(rw, uw)):
            if p == q:
                continue
            diffs += 1
            kind = None
            fp, fq = as_float(p), as_float(q)
            if fp is not None and fq is not None:
                kind = ratio_kind(fp, fq)
            if not kind and p < 0x200000 and q < 0x200000:
                kind = ratio_kind(p, q)
            if not kind:                      # halves and bytes of the word
                hp, hq = struct.unpack('<2h', struct.pack('<I', p)), struct.unpack('<2h', struct.pack('<I', q))
                ks = [ratio_kind(s, t) for s, t in zip(hp, hq) if s != t]
                if ks and all(ks):
                    kind = ks[0]
                else:
                    bp, bq = struct.pack('<I', p), struct.pack('<I', q)
                    ks = [ratio_kind(s, t) for s, t in zip(bp, bq) if s != t]
                    if ks and all(ks):
                        kind = ks[0]
            if kind:
                timing += 1
                where.append((k, kind, p, q))
        if timing >= a.min:
            found.append(dict(tu=x['tu'], name=x['name'], section=x['section'], size=x['size'], differing=diffs,
                              timing=timing, words=[dict(index=k, kind=kind, region='%#x' % p, us='%#x' % q)
                                                    for k, kind, p, q in where]))
    found.sort(key=lambda d: (d['tu'], d['name']))
    print('%-22s %-34s %7s %6s %6s' % ('unit', 'symbol', 'words', 'differ', 'timing'))
    for d in found:
        print('%-22s %-34s %7d %6d %6d %s' % (d['tu'][:22], d['name'][:34], d['size'] // 4, d['differing'], d['timing'],
                                             'rescaled' if d['timing'] == d['differing'] else 'mixed'))
    print('%d symbols; %d are the US table rescaled, %d mixed' % (
        len(found), sum(d['timing'] == d['differing'] for d in found), sum(d['timing'] != d['differing'] for d in found)))
    if a.json:
        Path(a.json).write_text(json.dumps(found, indent=1) + '\n')


if __name__ == '__main__':
    main()
