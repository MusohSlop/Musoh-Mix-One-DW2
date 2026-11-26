"""uniform.py: find the compile profiles under which every exact sidecar unit of a TU stays MATCH.

  python -B docs/wf/uniform.py [--jobs 3] [--tu NAME ...]    default: every TU that still has a queued row

For each TU it tries every compiler x assembler pair with the sidecars' own language and -G, without any extra
`--flag=-fno-...` (only -fno-exceptions stays), stops a pair at its first non-MATCH, and scores the TU's open rows
under the surviving pairs. Writes docs/census/uniform_MMDD.tsv (tu, exact units, uniform profiles, current exact
profiles, row scores per profile). main uses it for TU-uniform re-profiles (decision 3) and the closing audit; legacy
units without sidecars keep the profile recorded in config/units.json. Guest checkout: ~/wt/main (read only).
"""
import argparse
import csv
import datetime
import json
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402
import vm  # noqa: E402

CC = ['2.9-ee-990721', '2.9-ee-990721-divnop', '2.9-ee-990721-shortloop', '2.9-ee-990721-shortloop-recount',
      '2.9-ee-990721-olddor', '2.9-ee-990721-divnop-olddor', '2.9-ee-990721-divnop-1104', '2.9-ee-991111-01', '2.9-ee-991111']
AS = ['2.9-ee-991111a', '2.9-ee-991111-01-swap', '2.10-ee-001003-1', '2.9-ee-991111']

GUEST = r'''
import json, subprocess, sys, os, tempfile, concurrent.futures as cf
from pathlib import Path
repo = Path('/home/dw2/wt/main'); job = json.load(open(sys.argv[1])); ORIG = 'inputs/extracted/SLPM_620.05'
def prof(p, cc, a):
    q = [x for x in p if not (x.startswith('--flag=') and x != '--flag=-fno-exceptions')]
    for k, v in (('--compiler-version', cc), ('--assembler-version', a)):
        if k in q: q[q.index(k) + 1] = v
        else: q += [k, v]
    return q
def run(cmd, t=90):
    try: return subprocess.run(cmd, cwd=repo, capture_output=True, text=True, timeout=t)
    except subprocess.TimeoutExpired: return None
def test(u, cc, a, score):
    side = repo / u['side']; m = json.loads(side.read_text()); stem = side.name[:-10]
    src = next((side.parent / (stem + e) for e in ('.c', '.cpp') if (side.parent / (stem + e)).exists()), None)
    with tempfile.TemporaryDirectory() as t:
        o = Path(t) / 'x.o'
        r = run(['python3', 'tools/cc.py', str(src), '-o', str(o), *prof(m['compile'], cc, a), '-I', str(src.parent)])
        if r is None or r.returncode: return 'FAIL'
        opt = ['--symbol', u['symbol']] + m.get('check', [])
        if m.get('bindings'): opt += ['--bindings', str(repo / m['bindings'])]
        if not score:
            c = run(['python3', 'tools/check.py', '--original', ORIG, '--object', str(o), *opt])
            return 'MATCH' if c is not None and c.returncode == 0 else 'MISMATCH'
        d = run(['python3', 'tools/diff.py', '--original', ORIG, *opt, str(o)])
        s = [x for x in (d.stdout if d else '').splitlines() if x.startswith('score')]
        return int(s[-1].split()[1]) if s else 'FAIL'
def one(j):
    ok = {}; fails = {}
    for cc in job['cc']:
        for a in job['as']:
            bad = next((u['symbol'] for u in j['exact'] if test(u, cc, a, False) != 'MATCH'), None)
            if bad is None: ok[cc + '/' + a] = {r['symbol']: test(r, cc, a, True) for r in j['rows']}
            else:
                # the unit that failed goes first for the next pair, so hopeless pairs stop early
                j['exact'].sort(key=lambda u: u['symbol'] != bad); fails[cc + '/' + a] = bad
    return dict(tu=j['tu'], ok=ok, fails=fails)
with cf.ThreadPoolExecutor(int(sys.argv[2])) as ex:
    for r in ex.map(one, job['tus']): print(json.dumps(r), flush=True)
'''


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--jobs', type=int, default=3)
    ap.add_argument('--tu', nargs='*')
    a = ap.parse_args()
    qf = sorted((C.ROOT / 'docs/census').glob('queue_*.tsv'))[-1]
    queued = {r['addr'] for r in csv.DictReader(qf.open(encoding='utf-8'), delimiter='\t')}
    led = json.loads((C.ROOT / 'status/ledger.json').read_text(encoding='utf-8'))
    led = led if isinstance(led, list) else led.get('functions') or led.get('rows')
    by = {r['address']: r for r in led}
    tus = {}
    for side in sorted((C.ROOT / 'src').rglob('*.unit.json')):
        m = json.loads(side.read_text(encoding='utf-8'))
        r = by.get((m.get('functions') or [''])[0])
        if not r:
            continue
        t = tus.setdefault(r['tu'], dict(tu=r['tu'], exact=[], rows=[], current={}))
        e = dict(side=side.relative_to(C.ROOT).as_posix(), symbol=m.get('symbol') or r['symbol'])
        if r['address'] in queued:
            t['rows'].append(e)
        elif m['state'] == 'exact':
            t['exact'].append(e)
            p = m['compile']
            g = lambda k: p[p.index(k) + 1] if k in p else '-'  # noqa: E731
            key = g('--compiler-version') + '/' + g('--assembler-version')
            key += ''.join(' ' + x for x in p if x.startswith('--flag=') and x != '--flag=-fno-exceptions')
            t['current'][key] = t['current'].get(key, 0) + 1
    want = [t for t in tus.values() if t['exact'] and (t['tu'] in a.tu if a.tu else t['rows'])]
    job = dict(cc=CC, tus=want, **{'as': AS})
    d = '/home/dw2/dw2-cache/main'
    vm.run(f'mkdir -p {d}')
    with tempfile.TemporaryDirectory() as td:
        for n, s in (('uniform_jobs.json', json.dumps(job)), ('uniform.py', GUEST)):
            p = Path(td) / n
            p.write_text(s, encoding='utf-8', newline='\n')
            vm.put(p, f'{d}/{n}')
    r = vm.run(f'cd {d} && nice -n 19 python3 uniform.py uniform_jobs.json {a.jobs}', check=False, timeout=7200)
    res = {}
    for ln in r.stdout.splitlines():
        if ln.startswith('{'):
            x = json.loads(ln)
            res[x['tu']] = x
    if r.returncode:
        print('guest run failed:', r.stderr[-800:])
    out = C.ROOT / f'docs/census/uniform_{datetime.date.today():%m%d}.tsv'
    with out.open('w', newline='', encoding='utf-8') as f:
        w = csv.writer(f, delimiter='\t', lineterminator='\n')
        w.writerow(['tu', 'exact_units', 'current', 'uniform_profiles', 'row_scores'])
        for t in sorted(want, key=lambda t: t['tu']):
            x = res.get(t['tu'])
            if not x:
                continue
            cur = '; '.join(f'{k} x{v}' for k, v in sorted(t['current'].items()))
            sc = '; '.join(f'{k}: ' + ','.join(f'{s}={v}' for s, v in rs.items()) for k, rs in x['ok'].items())
            w.writerow([t['tu'], len(t['exact']), cur, '; '.join(x['ok']) or 'none', sc])
    print('wrote', out.relative_to(C.ROOT), len(res), 'TUs')


if __name__ == '__main__':
    main()
