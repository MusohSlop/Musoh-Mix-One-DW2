# sched2 list-scheduler sim for one block of a `-fsched-verbose-5 -dR` .sched2 dump (haifa 2.95 rank_for_schedule after reload).
# usage: s2sim.py DUMP BLOCKNO [PHANTOM=t,prio,...] ; prints the simulated order and the dump's own order.
# Env EXTRA="uid:pred1,pred2;..." adds true deps (latency 1); DROP="uid,uid" removes insns (as if deleted).
import re, sys, os
t = open(sys.argv[1]).read(); b = sys.argv[2]
i = t.index(';;   --- Region Dependences --- b %s bb 0' % b); j = t.index('Ready list initially', i)
k = t.index(';; Start of basic block %s,' % b); e = t.index(';; End of basic block %s' % b, k)
T = {}
for m in re.finditer(r';;\s+(\d+)\s+(-?\d+)\s+\d+\s+\d+\s+(\d+)\s+(\d+)\s+\d+ - +\d+\s+(\w+)\s*:([^\n]*)', t[i:j]):
    T[int(m.group(1))] = dict(prio=int(m.group(3)), cost=int(m.group(4)), unit=m.group(5), succ=[int(x) for x in m.group(6).split()])
body = t[k:e]
kind = {}  # (pred, succ) -> 'T' / 'A' / 'O'
for u in T:
    mm = re.search(r'^\((?:insn|jump_insn|call_insn)[^ ]* %d .*?(?=^\((?:insn|jump_insn|call_insn|code_label|note|barrier)|\Z)' % u, body, re.S | re.M)
    if not mm: continue
    s = mm.group(0)
    for kd, a in re.findall(r'insn_list(:REG_DEP_(?:ANTI|OUTPUT))? (\d+)', s):
        kind[(int(a), u)] = 'A' if 'ANTI' in kd else ('O' if kd else 'T')
order_dump = [int(x) for x in re.findall(r'scheduling insn <<<(\d+)>>>', t[j:t.index('Ready list (final)', j)])]
drop = set(int(x) for x in os.environ.get('DROP', '').split(',') if x)
for x in drop: T.pop(x, None)
for u in T: T[u]['succ'] = [s for s in T[u]['succ'] if s not in drop]
for spec in os.environ.get('EXTRA', '').split(';'):
    if not spec: continue
    u, ps = spec.split(':')
    for p in ps.split(','):
        T[int(p)]['succ'].append(int(u)); kind[(int(p), int(u))] = 'T'
pred = {u: [] for u in T}
for u, d in T.items():
    for s in d['succ']: pred[s].append(u)
def lat(p, u):
    return 0 if kind.get((p, u), 'T') != 'T' else T[p]['cost']
# recompute priorities (critical path) so DROP/EXTRA take effect
P = {}
def prio(u):
    if u in P: return P[u]
    v = T[u]['cost'] if not T[u]['succ'] else max(lat(u, s) + prio(s) for s in T[u]['succ'])
    if not T[u]['succ']: v = T[u]['cost']
    P[u] = v; return v
for u in T: prio(u)
luid = {u: n for n, u in enumerate(sorted(T))}
ph = [x for x in sys.argv[3:]]
def run():
    done = {}; t = 0; order = []; left = set(T); last = None; md_busy = 0
    while left:
        t += 1
        ready = [u for u in left if all(p in done and done[p] + lat(p, u) <= t for p in pred[u])]
        def cls(u):
            if last is None: return 3
            kd = kind.get((last, u))
            if kd == 'T' and T[last]['cost'] > 1: return 1
            if kd in ('A', 'O'): return 2
            return 3
        ready.sort(key=lambda u: (-P[u], -cls(u), -len(T[u]['succ']), luid[u]))
        slots = 2; mem = 1; alu = 2
        for spec in ph:
            pt = int(spec.split(',')[0])
            if pt == t: slots -= 1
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
                if md_busy >= t: continue
                md_busy = t + 1
            slots -= 1; done[u] = t; order.append(u); left.discard(u); last = u
    return order
o = run()
print('sim ', ' '.join(map(str, o)))
print('dump', ' '.join(map(str, order_dump)), '(same)' if o == order_dump else '(DIFF)')
tgt = os.environ.get('TGT')
if tgt:
    tg = [int(x) for x in tgt.split()]
    tg = [x for x in tg if x in T]; n = 0
    while n < len(o) and n < len(tg) and o[n] == tg[n]: n += 1
    print('tgt ', ' '.join(map(str, tg)), 'MATCH' if o == tg else 'prefix %d' % n)
