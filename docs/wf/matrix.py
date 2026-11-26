"""python -B docs/wf/matrix.py OUT CC/AS [CC/AS...]: every exact sidecar unit under each profile (guest, 4 jobs); tsv of results."""
import csv, json, sys, tempfile
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C, vm, uniform as U  # noqa: E401,E402
out, *ps = sys.argv[1:]
led = json.loads((C.ROOT/'status/ledger.json').read_text(encoding='utf-8'))
led = led if isinstance(led, list) else led.get('functions') or led.get('rows')
by = {r['address']: r for r in led}
units = []
for side in sorted((C.ROOT/'src').rglob('*.unit.json')):
    m = json.loads(side.read_text(encoding='utf-8'))
    if m['state'] != 'exact': continue
    r = by.get((m.get('functions') or [''])[0])
    if not r: continue
    units.append(dict(side=side.relative_to(C.ROOT).as_posix(), symbol=m.get('symbol') or r['symbol'], tu=r['tu']))
G = U.GUEST.split('def one(j)')[0] + r'''
ps = [tuple(p.split('/')) for p in job['ps']]
def one(u): return dict(u, res=[test(u, cc, a, False) for cc, a in ps])
with cf.ThreadPoolExecutor(4) as ex:
    for r in ex.map(one, job['units']): print(json.dumps(r), flush=True)
'''
d = '/home/dw2/dw2-cache/main'
with tempfile.TemporaryDirectory() as td:
    for n, s in (('m_jobs.json', json.dumps(dict(units=units, ps=ps))), ('m.py', G)):
        p = Path(td)/n; p.write_text(s, encoding='utf-8', newline='\n'); vm.put(p, f'{d}/{n}')
r = vm.run(f'cd {d} && nice -n 19 python3 m.py m_jobs.json', check=False, timeout=7200)
rows = [json.loads(x) for x in r.stdout.splitlines() if x.startswith('{')]
with open(out, 'w', newline='', encoding='utf-8') as f:
    w = csv.writer(f, delimiter='\t', lineterminator='\n'); w.writerow(['tu', 'symbol', 'side', *ps])
    for x in rows: w.writerow([x['tu'], x['symbol'], x['side'], *x['res']])
print(len(units), len(rows), r.stderr[-300:])
for i, p in enumerate(ps): print(p, sum(x['res'][i] == 'MATCH' for x in rows))
