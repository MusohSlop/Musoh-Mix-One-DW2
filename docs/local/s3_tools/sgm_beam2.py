import sys; pre = eval(sys.argv[1]); W = int(sys.argv[2]); D = int(sys.argv[3]); sys.argv = ['x', '../sgm/d52.sched2']
import dsx, sgm_s2x as s2x, os
s2x.ALAT = None if os.environ.get('ALATN') else 1
C = [c for c in dsx.cands() if c[0] != 'hoist']
beam = [()]; seen = set()
print('premise', dsx.run(pre)[:2])
for d in range(D):
    res = []
    for b in beam:
        for c in C:
            if c in b: continue
            key = tuple(sorted(map(str, b + (c,))))
            if key in seen: continue
            seen.add(key)
            try: n, kt, o, L = dsx.run(pre + list(b) + [c])
            except Exception: continue
            res.append((L - n, kt, b + (c,), n, L, o))
    res.sort(key=lambda r: (r[0], r[1]))
    print('depth', d + 1)
    for r in res[:6]: print('  ', r[3], '/', r[4], 'kt', r[1], r[2])
    if res and res[0][0] == 0: print(res[0][5]); break
    beam = [r[2] for r in res[:W]]
