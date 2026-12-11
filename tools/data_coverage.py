#!/usr/bin/env python3
"""Coverage of the data sections by proven source (PC port phase 1).

    python3 tools/data_coverage.py --summary DATA_CHECK_OUT/summary.json --objects LINK_RUN/output/objects.json
        [--region jp] [--json OUT] [--gaps N]

Combines the ranges that tools/data_check_all.py proved (data sources) with the owned data that the
link run's function objects proved (`owned_data` MATCH entries), and reports per section how many
bytes, and how many non-zero bytes, are still not produced by any proven source. --gaps lists the
largest uncovered non-zero ranges with their nearest preceding symbol.
"""
import argparse, bisect, json, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import data_units  # noqa: E402

SECS = ('.data', '.rodata', '.sdata', '.lit4', '.sbss', '.bss')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--summary', required=True)
    ap.add_argument('--objects', required=True)
    ap.add_argument('--region', default='jp')
    ap.add_argument('--json')
    ap.add_argument('--gaps', type=int, default=0)
    a = ap.parse_args()
    img, rows = data_units.inventory(a.region)
    cov = {s: bytearray(img.sections[s]['size']) for s in SECS}
    def mark(addr, size, src):
        sec = img.section_of(addr)
        if sec in cov:
            base = img.sections[sec]['addr']
            for x in range(max(addr, base), min(addr + size, base + len(cov[sec]))):
                cov[sec][x - base] |= src
    for u in json.loads(Path(a.summary).read_text())['units']:
        for c in u.get('covered', []):
            mark(int(c['address'], 16), c['size'], 1)
    for o in json.loads(Path(a.objects).read_text()):
        for f in o['functions']:
            for c in f['checker'].get('owned_data', []):
                if c['status'] == 'MATCH':
                    mark(int(c['original_address'], 16), c['size'], 2)
    out = {}
    starts = sorted((r['address'], r['name'], r['tu']) for r in rows if r['section'])
    keys = [s[0] for s in starts]
    gaps = []
    for sec in SECS:
        x = img.sections[sec]
        raw = bytes(x['size']) if x['type'] == 8 else img.data[x['off']:x['off'] + x['size']]
        c = cov[sec]
        n = len(c)
        res = dict(size=n, by_data_sources=sum(1 for v in c if v & 1), by_function_objects=sum(1 for v in c if v & 2),
                   covered=sum(1 for v in c if v), uncovered=sum(1 for v in c if not v),
                   uncovered_nonzero=sum(1 for i in range(n) if not c[i] and raw[i]))
        out[sec] = res
        i = 0
        while i < n:
            if not c[i] and raw[i]:
                j = i
                while j < n and not c[j]:
                    j += 1
                nz = sum(1 for k in range(i, j) if raw[k])
                addr = x['addr'] + i
                p = bisect.bisect_right(keys, addr) - 1
                near = f'{starts[p][1]} ({starts[p][2]}) +{addr - starts[p][0]:#x}' if p >= 0 else '-'
                gaps.append(dict(section=sec, address=hex(addr), size=j - i, nonzero=nz, near=near))
                i = j
            else:
                i += 1
    print(f"{'section':8} {'size':>8} {'data src':>9} {'functions':>9} {'covered':>8} {'left':>8} {'left !=0':>9}")
    for sec, r in out.items():
        print(f"{sec:8} {r['size']:8} {r['by_data_sources']:9} {r['by_function_objects']:9} {r['covered']:8} "
              f"{r['uncovered']:8} {r['uncovered_nonzero']:9}")
    gaps.sort(key=lambda g: -g['nonzero'])
    for g in gaps[:a.gaps]:
        print('  gap', g['section'], g['address'], g['size'], 'B', g['nonzero'], 'non-zero, after', g['near'])
    if a.json:
        Path(a.json).write_text(json.dumps(dict(region=a.region, sections=out, gaps=gaps), indent=1) + '\n', newline='\n')


if __name__ == '__main__':
    main()
