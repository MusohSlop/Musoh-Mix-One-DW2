import json, sys, itertools
b = open(sys.argv[1]).read()
a = b.index('    KPutsSetRGBAll'); a = b.index('\n', a) + 1; e = b.index('    if (mode)'); R = b[a:e]
OLDU = "    u1 = u0 + ((lc - fc + 1) * size - 2);\n"
OLDV = "    v1 = v0 + ((lr - fr + 1) * size - 2);\n"
S = ["    sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0 << 4;\n", "    sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1 << 4;\n",
     "    sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1 << 4;\n", "    sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0 << 4;\n"]
blk = ''.join(S); assert blk in R and OLDU in R and OLDV in R
F = {'m2': ("    u1 = (lc - fc + 1) * size - 2; u1 += u0;\n", "    v1 = (lr - fr + 1) * size - 2; v1 += v0;\n"),
     'm3': ("    u1 = (lc - fc + 1) * size - 2; u1 = u0 + u1;\n", "    v1 = (lr - fr + 1) * size - 2; v1 = v0 + v1;\n")}
out = {}
for fu in F:
    for fv in F:
        for p in itertools.permutations(range(4)):
            out['%s%s_%s' % (fu, fv, ''.join(map(str, p)))] = R.replace(OLDU, F[fu][0]).replace(OLDV, F[fv][1]).replace(blk, ''.join(S[i] for i in p))
json.dump(out, open(sys.argv[2], 'w')); print(len(out))
