# dependence-change search over s2x model
import sys, copy, itertools; sys.path.insert(0, r'F:/Claude Decomps/DW2/worktrees/s3/docs/local/s3_tools'); import sgm_s2x as s2x
M0 = s2x.load(sys.argv[1] if len(sys.argv) > 1 else '../sgm/d52.sched2', 4)
TG = s2x.TGT; pos_t = {u: i for i, u in enumerate(TG)}
def apply(mods):
    M = dict(M0); T = {u: dict(d, succ=list(d['succ'])) for u, d in M0['T'].items()}; kind = dict(M0['kind']); chain = list(M0['chain'])
    for m in mods:
        if m[0] == 'add':
            _, p, s, k = m
            if s not in T[p]['succ']: T[p]['succ'].append(s)
            kind[(p, s)] = k
        elif m[0] == 'del':
            _, p, s = m; T[p]['succ'].remove(s)
        elif m[0] == 'kind':
            _, p, s, k = m; kind[(p, s)] = k
        elif m[0] == 'cost':
            T[m[1]]['cost'] = m[2]
        elif m[0] == 'split':
            u = m[1]; v = u + 1000; T[v] = dict(cost=1, unit=T[u]['unit'], succ=T[u]['succ']); T[u]['succ'] = [v]
            for s_ in T[v]['succ']: kind[(v, s_)] = kind.get((u, s_), 'T')
            kind[(u, v)] = 'T'; chain.insert(chain.index(u) + 1, v); M['W'] = M0['W']
        elif m[0] == 'bar':
            u = m[1]; i = chain.index(u)
            for p in chain[:i]:
                if u not in T[p]['succ']: T[p]['succ'].append(u); kind[(p, u)] = 'A'
            for s_ in chain[i + 1:]:
                if s_ not in T[u]['succ']: T[u]['succ'].append(s_); kind[(u, s_)] = 'T'
                else: kind[(u, s_)] = 'T'
        elif m[0] == 'mv':
            u = m[1]; chain.remove(u); chain.insert(m[2], u)
        elif m[0] == 'hoist':
            u = m[1]; del T[u]; chain.remove(u)
            for d in T.values():
                if u in d['succ']: d['succ'].remove(u)
    M['T'] = T; M['kind'] = kind; M['chain'] = chain
    return M
def run(mods):
    M = apply(mods); o, cyc, P = s2x.sim(M)
    tg = []
    for x in TG:
        if x in M['T']: tg.append(x)
        if x + 1000 in M['T']: tg.append(x + 1000)
    n = 0
    while n < len(o) and o[n] == tg[n]: n += 1
    pt = {u: i for i, u in enumerate(tg)}; p = [pt[x] for x in o]
    kt = sum(1 for i in range(len(p)) for j in range(i + 1, len(p)) if p[i] > p[j])
    return n, kt, o, len(tg)
def cands():
    ch = M0['chain']; C = []
    for i, p in enumerate(ch):
        for s in ch[i + 1:]:
            if s in M0['T'][p]['succ']:
                C.append(('del', p, s))
                k = M0['kind'].get((p, s), 'T'); C += [('kind', p, s, k2) for k2 in 'TA' if k2 != k]
            else:
                C += [('add', p, s, 'T'), ('add', p, s, 'A')]
    for u in ch:
        C += [('cost', u, c) for c in (1, 2, 3, 4) if c != M0['T'][u]['cost']]
        C.append(('hoist', u))
        if u in (260,): C.append(('split', u))
    return C
if __name__ == '__main__':
    C = cands(); W = int(sys.argv[2]) if len(sys.argv) > 2 else 20; D = int(sys.argv[3]) if len(sys.argv) > 3 else 3
    print('cands', len(C), 'base', run([])[:2])
    beam = [()]; seen = set()
    for d in range(D):
        res = []
        for b in beam:
            for c in C:
                if c in b: continue
                key = tuple(sorted(map(str, b + (c,))))
                if key in seen: continue
                seen.add(key)
                try: n, kt, o, L = run(list(b) + [c])
                except Exception as e: continue
                res.append((-(n - L), kt, b + (c,), n, L))
        res.sort(key=lambda r: (r[0], r[1]))
        print('depth', d + 1)
        for r in res[:8]: print('  ', r[3], '/', r[4], 'kt', r[1], r[2])
        if res and res[0][0] == 0: break
        beam = [r[2] for r in res[:W]]
