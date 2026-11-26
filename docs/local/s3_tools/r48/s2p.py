# s2x: s2sim with chain-order luids and phantom asm nodes. lib use: load(dump,blk) -> M; sim(M, asms) -> order
import re, sys, itertools
def load(path, b):
    t = open(path).read()
    i = t.index(';;   --- Region Dependences --- b %s bb 0' % b); j = t.index('Ready list initially', i)
    k = t.index(';; Start of basic block %s,' % b); e = t.index(';; End of basic block %s' % b, k)
    T = {}; chain = []
    for m in re.finditer(r';;\s+(\d+)\s+(-?\d+)\s+\d+\s+\d+\s+(\d+)\s+(\d+)\s+\d+ - +\d+\s+(\w+)\s*:([^\n]*)', t[i:j]):
        u = int(m.group(1)); chain.append(u)
        T[u] = dict(cost=int(m.group(4)), unit=m.group(5), succ=[int(x) for x in m.group(6).split()])
    body = t[k:e]; kind = {}; R = {}; W = {}; ld = set(); st = set()
    for mm in re.finditer(r'^\((?:insn|jump_insn|call_insn)[^ ]* (\d+) .*?(?=^\((?:insn|jump_insn|call_insn|code_label|note|barrier)|\Z)', body, re.S | re.M):
        u = int(mm.group(1)); s = mm.group(0)
        for kd, a in re.findall(r'insn_list(:REG_DEP_(?:ANTI|OUTPUT))? (\d+)', s):
            kind[(int(a), u)] = 'A' if 'ANTI' in kd else ('O' if kd else 'T')
        pat = re.split(r'\(insn_list|\(expr_list', s)[0]
        sets = re.findall(r'\(set \((?:reg[^ ]*) (\d+)', pat)
        W[u] = set(int(x) for x in sets) | set(int(x) for x in re.findall(r'\(clobber \(reg:\w+ (\d+)', pat))
        allr = [int(x) for x in re.findall(r'\(reg[/\w]*:\w+ (\d+)', pat)]
        R[u] = set(allr) - W[u]
        # regs read as sources (approx: any reg occurrence other than a pure dest)
        if re.search(r'\(set \(mem', pat): st.add(u); R[u] |= set(allr)
        elif '(mem' in pat: ld.add(u)
        for x in W[u]:
            if allr.count(x) > 1: R[u].add(x)
    return dict(T=T, chain=chain, kind=kind, R=R, W=W, ld=ld, st=st)
def build(M, asms):
    # asms: list of (pos, rd set, wr set, mem bool); pos = index in chain before which asm sits
    T = {u: dict(d, succ=list(d['succ'])) for u, d in M['T'].items()}; kind = dict(M['kind'])
    chain = list(M['chain'])
    for n, (pos, rd, wr, mem) in enumerate(asms):
        a = 'P%d' % n
        T[a] = dict(cost=1, unit='none', succ=[])
        before = chain[:pos]; after = chain[pos:]
        def dep(p, s, k):
            if s not in T[p]['succ']: T[p]['succ'].append(s); kind[(p, s)] = k
        isW = lambda u, r: r in (M['W'].get(u, set()) if not str(u).startswith('P') else T[u]['W'])
        isR = lambda u, r: r in (M['R'].get(u, set()) if not str(u).startswith('P') else T[u]['R'])
        T[a]['W'] = set(wr); T[a]['R'] = set(rd)
        for r in rd | wr:
            for u in reversed(before):
                if isW(u, r): dep(u, a, 'T' if r in rd else 'O'); break
                if r in wr and isR(u, r): dep(u, a, 'A')
            for u in after:
                if isR(u, r) and r in wr: dep(a, u, 'T')
                if isW(u, r): dep(a, u, 'A' if r not in wr else 'O'); break
        if mem:
            for u in before:
                if not str(u).startswith('P') and (u in M['ld'] or u in M['st']): dep(u, a, 'A' if u in M['ld'] else 'O')
            for u in after:
                if not str(u).startswith('P') and (u in M['ld'] or u in M['st']): dep(a, u, 'T' if u in M['ld'] else 'O')
        chain.insert(pos, a)
    return T, kind, chain
ALAT = 1
PD = {}
def sim(M, asms=(), slot=True, extra=()):
    T, kind, chain = build(M, asms)
    for (p, s) in extra: T[p]['succ'].append(s); kind[(p, s)] = 'T'
    pred = {u: [] for u in T}
    for u, d in T.items():
        for s in d['succ']: pred[s].append(u)
    lat = lambda p, u: ((T[p]['cost'] if ALAT is None else ALAT) if kind.get((p, u), 'T') != 'T' else T[p]['cost'])
    P = {}
    def prio(u):
        if u not in P:
            P[u] = T[u]['cost'] if not T[u]['succ'] else max(lat(u, s) + prio(s) for s in T[u]['succ'])
        return P[u]
    for u in T: prio(u)
    for u in PD:
        if u in P: P[u] += PD[u]
    luid = {u: n for n, u in enumerate(chain)}
    done = {}; t = 0; order = []; left = set(T); last = None; md = 0; cyc = []
    while left:
        t += 1
        ready = [u for u in left if all(p in done and done[p] + lat(p, u) <= t for p in pred[u])]
        def cls(u):
            if last is None: return 3
            kd = kind.get((last, u))
            if kd is None or lat(last, u) == 1: return 3
            if kd == 'T': return 1
            if kd in ('A', 'O'): return 2
            return 3
        ready.sort(key=lambda u: (-P[u], -cls(u), -len(T[u]['succ']), luid[u]))
        slots = 2; mem = 1; alu = 2; c = []
        for u in ready:
            if slots == 0: break
            un = T[u]['unit']
            if un == 'memory':
                if not mem: continue
                mem -= 1
            elif un == 'alu':
                if not alu: continue
                alu -= 1
            elif un.startswith('r5900imul'):
                if md >= t: continue
                md = t + 1
            if un != 'none' or slot: slots -= 1
            done[u] = t; order.append(u); left.discard(u); last = u; c.append(u)
        cyc.append(c)
    return order, cyc, P
TGT = [int(x) for x in "279 267 281 289 260 270 292 297 294 274 283 275 299 286 311 347 338 333 305 349 325 350 301 352 306 337 315 341 327 308 342 320 328 322 344 330".split()]
def pref(o):
    o = [x for x in o if not str(x).startswith('P')]; n = 0
    while n < len(o) and o[n] == TGT[n]: n += 1
    return n
if __name__ == '__main__':
    M = load(sys.argv[1], sys.argv[2])
    o, cyc, P = sim(M)
    print(' '.join(map(str, o)), pref(o)); print(cyc)
