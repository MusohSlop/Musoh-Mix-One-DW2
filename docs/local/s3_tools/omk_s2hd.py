import sys, copy, inspect; sys.path.insert(0, r'F:\Claude Decomps\DW2\worktrees\s3\docs\local\s3_tools')
import sgm_s2x as X
src = inspect.getsource(X.sim).replace("def sim(M, asms=(), slot=True, extra=()):", "def sim2(M, asms=(), slot=True, extra=(), noslot=()):").replace("if un != 'none' or slot: slots -= 1", "if u not in noslot: slots -= 1").replace("lat = lambda p, u: (", "lat = lambda p, u: 1 if u in L1 else (")
X.L1 = {175}
exec(src, X.__dict__); sim2 = X.sim2
M = X.load(sys.argv[1], '5')
# Hd_120 uids: dli 147, barrier 151, =m 153, gScreenX 157, li12 199, gResV 162, mult 201, lui mojitb 196, div 163, trap 166,
# gScreenY 168, lo mojitb 197, dload 173, asm 175, addu t1 205, left 159, zstores 178(z3) 188 191 194, trap 183, lui O 269, addiu 270, sll 268, addu 272
names = {147:'dli',157:'gsx',199:'li12',162:'grv',201:'mult',196:'luim',163:'div',166:'trap1',168:'gsy',197:'lom',173:'dld',205:'addt1',159:'left',
         178:'z3',183:'trap2',269:'luiO',270:'loO',268:'sll',272:'addt2',207:'cols',314:'t4',293:'a3'}
want = 'gsx li12 grv mult dli luim div trap1 gsy lom dld addt1 left luiO loO z3 sll Z0 addt2 Z1 t4 Z2 a3 cols'
def show(tag, M2, **kw):
    o, cyc, P = sim2(M2, **kw)
    nm = dict(names)
    print(tag, ' | '.join(' '.join(nm.get(u, str(u)) for u in c) for c in cyc[15:32]))
def drop(M, us):
    M2 = copy.deepcopy(M)
    for u in us:
        M2['T'].pop(u)
        for d in M2['T'].values():
            if u in d['succ']: d['succ'].remove(u)
        M2['chain'] = [x for x in M2['chain'] if x != u]
    return M2
show('base', M)
show('noslot175', M, noslot={175})
show('nobar', drop(M, [151]))
show('nobar_noslot175', drop(M, [151]), noslot={175})
show('nobar153_noslot175', drop(M, [151, 153]), noslot={175})
show('nobar_noslot175_153', drop(M, [151]), noslot={175, 153})
M2 = drop(M, [151])
o, cyc, P = sim2(M2, noslot={175})
for u in (147, 175, 178, 188, 191, 194, 183, 196, 270, 269):
    print(u, names.get(u), 'P', P[u], 'succ', M2['T'][u]['succ'][:10], 'pred', [p for p in M2['T'] if u in M2['T'][p]['succ']][:10])
print()
for tag, us, ns in (('nobar', [151], set()), ('nobar_ns175', [151], {175}), ('nobar_ns175_153', [151], {175, 153}), ('nobar153_ns175', [151, 153], {175}), ('nobarx_ns175', [151, 149], {175})):
    o, cyc, P = sim2(drop(M, us), noslot=ns, extra=((147, 175),))
    print(tag, 'Pdli', P[147], ' | '.join(' '.join(names.get(u, str(u)) for u in c) for c in cyc[14:31]))
print()
o, cyc, P = sim2(M, noslot={151, 153, 175, 149})
print('easm-check', ' | '.join(' '.join(names.get(u, str(u)) for u in c) for c in cyc[14:31]))
print('want gsx li12 | grv mult | dli luim | div trap1 | gsy lom | dld addt1 | left luiO | loO z3 | sll Z0 | addt2 Z1 | t4 Z2 | a3 cols')
def dropE(M2, edges):
    for p, s in edges:
        if s in M2['T'][p]['succ']: M2['T'][p]['succ'].remove(s)
    return M2
for tag, us, ns, ed, ext in (
    ('A nobar ns153,175 -z3trap', [151], {153, 175}, [(178, 183)], ((147, 175),)),
    ('B nobar153 ns175 -z3trap', [151, 153], {175}, [(178, 183)], ((147, 175),)),
    ('C nobar153 ns175 -z3trap +trap>z3', [151, 153], {175}, [(178, 183)], ((147, 175), (183, 178))),
    ('D nobar153,175 -z3trap +trap>z3', [151, 153, 175], set(), [(178, 183)], ((147, 178), (183, 178), (147,188),(147,191),(147,194))),
    ('E nobar153 ns175 +trap>z3 keep', [151, 153], {175}, [], ((147, 175), (183, 178))),
    ):
    M2 = dropE(drop(M, us), ed)
    try:
        o, cyc, P = sim2(M2, noslot=ns, extra=ext)
        print(tag, ' | '.join(' '.join(names.get(u, str(u)) for u in c) for c in cyc[14:31]))
    except RecursionError: print(tag, 'cycle')
for tag, us, ns, ext in (
    ('F nobar153 ns175', [151, 153], {175}, ((147, 175), (183, 178), (178, 284), (178, 297))),
    ('G nobar153,175', [151, 153, 175], set(), ((147, 178), (183, 178), (147,188),(147,191),(147,194), (178, 284), (178, 297))),
    ('H nobar ns153,175', [151], {153, 175}, ((147, 175), (183, 178), (178, 284), (178, 297))),
    ):
    M2 = dropE(drop(M, us), [(178, 183)])
    o, cyc, P = sim2(M2, noslot=ns, extra=ext)
    print(tag, ' | '.join(' '.join(names.get(u, str(u)) for u in c) for c in cyc[14:31]))
