import json, re, sys, collections
rows = [json.loads(l) for l in open(sys.argv[1])]
kv = lambda s: dict(re.findall(r'(\w+) (-?\d+)', s))
stats = collections.Counter()
risk = []; gain = []
for r in rows:
    ev = r.get('ev', [])
    pend = None; blocked = 0; dels = 0
    for e in ev:
        if e.startswith('OBSD'):
            pend = kv(e.split(' ', 2)[2]); continue
        site = e[3]; d = kv(e.split(' ', 2)[2])
        if d.get('del') == '1' and pend is not None:
            dels += 1
            b = (site == '1' and pend['in'] == '1' and pend['out'] == '1' and pend['eqp'] == '1') or (site == '2' and pend['out'] == '0')
            stats[(r['state'], site, 'D-blocked' if b else 'kept')] += 1
            blocked += b
        pend = None
    if blocked:
        (risk if r['state'] == 'exact' else gain).append((r['unit'], r['cv'], blocked, dels))
for k, v in sorted(stats.items()): print(k, v)
print('units', len(rows), 'exact-with-blocked', len(risk), 'nonexact-with-blocked', len(gain))
json.dump({'risk': risk, 'gain': gain}, open(sys.argv[2], 'w'), indent=1)
for x in risk: print('RISK', x)
for x in gain: print('GAIN', x)
