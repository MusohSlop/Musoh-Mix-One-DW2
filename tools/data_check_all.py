#!/usr/bin/env python3
"""Run tools/data_check.py on every src/**/_data.c in parallel; write one summary JSON.

    python3 tools/data_check_all.py [--region jp] [--jobs 12] --out DIR
DIR/summary.json holds per-unit status and the covered address ranges; DIR/<unit>.json each report.
"""
import argparse, concurrent.futures as cf, json, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def one(src, region, out):
    name = str(src.parent.relative_to(ROOT / 'src')).replace('/', '__')
    rep = out / (name + '.json')
    r = subprocess.run([sys.executable, str(ROOT / 'tools/data_check.py'), str(src), '--region', region,
                        '--out', str(out / 'obj' / name), '--json', str(rep)], capture_output=True, text=True)
    if rep.exists() and r.returncode in (0, 1):
        d = json.loads(rep.read_text())
        return dict(unit=name, tu=d['tu'], status=d['status'], symbols=len(d['symbols']),
                    exact=sum(1 for s in d['symbols'] if s['status'] == 'MATCH'), missing=len(d['missing']),
                    problems=d['problems'], covered=d['covered'],
                    mismatches=[dict(symbol=s['symbol'], reason=s.get('reason'), first=s.get('first_difference'))
                                for s in d['symbols'] if s['status'] != 'MATCH'])
    return dict(unit=name, status='INVALID', error=(r.stdout + r.stderr).strip()[-600:])


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--region', default='jp')
    ap.add_argument('--jobs', type=int, default=12)
    ap.add_argument('--out', required=True)
    a = ap.parse_args()
    out = Path(a.out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    srcs = sorted((ROOT / 'src').rglob('_data.c'))
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        res = list(ex.map(lambda s: one(s, a.region, out), srcs))
    (out / 'summary.json').write_text(json.dumps(dict(region=a.region, units=res), indent=1) + '\n')
    c = {}
    for r in res:
        c[r['status']] = c.get(r['status'], 0) + 1
    print(len(res), 'units:', c, ' symbols exact:', sum(r.get('exact', 0) for r in res), '/',
          sum(r.get('symbols', 0) for r in res))


if __name__ == '__main__':
    main()
