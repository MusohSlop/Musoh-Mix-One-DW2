import sys, itertools; sys.path.insert(0, 'py'); import s2x
M = s2x.load('d52.sched2', 4); s2x.ALAT = 1
TG = s2x.TGT; pos_t = {u: i for i, u in enumerate(TG)}
def kt(o):
    o = [x for x in o if not str(x).startswith('P')]
    p = [pos_t[x] for x in o]
    return sum(1 for i in range(len(p)) for j in range(i + 1, len(p)) if p[i] > p[j])
slot = sys.argv[1] == 'slot'
regs = [2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 18]
n = len(M['chain'])
cands = []
for pos in range(n + 1):
    for k in (1, 2):
        for rs in itertools.combinations(regs, k):
            for mode in ('rw', 'r', 'w'):
                for mem in (0, 1):
                    rd = set(rs) if mode in ('rw', 'r') else set(); wr = set(rs) if mode in ('rw', 'w') else set()
                    cands.append((pos, rd, wr, mem))
    cands.append((pos, set(), set(), 1))
# positions refer to the chain with earlier asms inserted; keep asms sorted by pos and adjust
def ins(base, a):
    # base: list of asms with positions in ORIGINAL chain index; convert to build positions
    L = sorted(base + [a], key=lambda x: x[0])
    return [(p + i, rd, wr, m) for i, (p, rd, wr, m) in enumerate(L)], L
beam = [((kt(s2x.sim(M, [], slot)[0]), 0), [])]
for depth in range(int(sys.argv[2])):
    nb = []
    for sc, base in beam:
        for a in cands:
            b, L = ins(base, a)
            o = s2x.sim(M, b, slot)[0]
            nb.append(((kt(o), -s2x.pref(o)), L, o))
    nb.sort(key=lambda x: x[0])
    seen = set(); beam = []
    for sc, L, o in nb:
        key = tuple(o)
        if key in seen: continue
        seen.add(key); beam.append((sc, L))
        if len(beam) == 6: break
    print('depth', depth + 1)
    for sc, L in beam[:4]:
        print(' ', sc, [(p, sorted(rd), sorted(wr), m) for p, rd, wr, m in L])
    o = s2x.sim(M, ins(beam[0][1][:-1], beam[0][1][-1])[0], slot)[0]
    print('  best order', ' '.join(map(str, o)))
