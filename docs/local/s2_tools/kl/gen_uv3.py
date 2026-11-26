import json, sys, itertools
b = open(sys.argv[1]).read()
a = b.index('    KPutsSetRGBAll'); a = b.index('\n', a) + 1; e = b.index('    if (mode)'); R = b[a:e]
V0 = "    v0 = fr * size + 1;\n"; U0 = "    u0 = fc * size + 1;\n"
U1 = "    u1 = (lc - fc + 1) * size - 2; u1 += u0;\n"; V1 = "    v1 = (lr - fr + 1) * size - 2; v1 += v0;\n"
for s in (V0, U0, U1, V1): assert s in R
out = {}
base = R.replace(V0, '@A').replace(U0, '@B').replace(U1, '@C').replace(V1, '@D')
# slots in order A B C D; assign statements to slots respecting defs (v0,u0 before u1,v1)
for p in itertools.permutations([V0, U0, U1, V1]):
    if p.index(U1) < p.index(U0) or p.index(V1) < p.index(V0): continue
    t = base
    for slot, s in zip('ABCD', p): t = t.replace('@' + slot, s)
    out['p' + ''.join('xyuv'[[V0, U0, U1, V1].index(s)] for s in p)] = t
json.dump(out, open(sys.argv[2], 'w')); print(len(out))
