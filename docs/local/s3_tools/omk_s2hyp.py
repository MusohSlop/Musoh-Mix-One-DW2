import sys; sys.path.insert(0, r'F:\Claude Decomps\DW2\worktrees\s3\docs\local\s3_tools')
import sgm_s2x as X
M = X.load(sys.argv[1], '5')
T, chain = M['T'], M['chain']
want = [157,196,162,198,147,193,163,166,168,194,179,202,159,266,267,191,265,188,269,173,311,176,290,204]
def run(name, M2):
    o = X.sim(M2)[0]
    o2 = [u for u in o if u in want]
    i0 = 0
    print(name, ' '.join(map(str, o2[:len(want)])), 'OK' if o2[:len(want)] == want else '')
import copy
run('base', M)
def mod(drop_edges=(), add_edges=(), move_after=None, dropn=()):
    M2 = copy.deepcopy(M)
    for p, s in drop_edges:
        M2['T'][p]['succ'].remove(s)
    for p, s, k in add_edges:
        M2['T'][p]['succ'].append(s); M2['kind'][(p, s)] = k
    if move_after:
        what, after = move_after
        ch = [u for u in M2['chain'] if u not in what]
        i = ch.index(after) + 1
        M2['chain'] = ch[:i] + list(what) + ch[i:]
    for u in dropn:
        M2['T'].pop(u)
        for d in M2['T'].values():
            if u in d['succ']: d['succ'].remove(u)
        M2['chain'] = [x for x in M2['chain'] if x != u]
    return M2
print('succ183', T[183]['succ'], 'succ173', T[173]['succ'], 'succ151', len(T[151]['succ']))
for k in ('T', 'A', 'O'):
    run('z12after183_'+k, mod([(173,183),(176,183)], [(183,173,k),(183,176,k)], ((173,176), 183)))
    run('z12after183_nobar_'+k, mod([(173,183),(176,183)], [(183,173,k),(183,176,k)], ((173,176), 183), dropn=(151,153,149)))
    run('z12after191_188_'+k, mod([(173,183),(176,183)], [(183,173,k),(183,176,k)], ((173,176), 188)))
    run('z12after191_188_nobar_'+k, mod([(173,183),(176,183)], [(183,173,k),(183,176,k)], ((173,176), 188), dropn=(151,153,149)))
run('nobar', mod(dropn=(151,153,149)))
M2 = mod([(173,183),(176,183)], [(183,173,'T'),(183,176,'T')], ((173,176), 183), dropn=(151,153,149))
o, cyc, P = X.sim(M2)
for u in (147,193,173,176,188,191,183,204,198,157,162,196): print(u, P[u], M2['T'][u]['succ'][:8], cyc.get(u) if isinstance(cyc, dict) else '')
for dn in ((151,153,149), ()):
    M3 = mod([(173,183),(176,183)], [(183,173,'T'),(183,176,'T'),(173,281,'O'),(173,294,'T'),(176,281,'O'),(176,294,'T')], ((173,176), 183), dropn=dn)
    run('full' + str(len(dn)), M3)
    M4 = mod([(173,183),(176,183)], [(183,173,'T'),(183,176,'T'),(173,281,'O'),(173,294,'T'),(176,281,'O'),(176,294,'T'),(147,176,'T'),(147,188,'T'),(147,191,'T')], ((173,176), 183), dropn=dn)
    run('fullsucc' + str(len(dn)), M4)
