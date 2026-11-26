import json, sys
b = open(sys.argv[1]).read()
a = b.index('    KPutsSetRGBAll'); a = b.index('\n', a) + 1; e = b.index('    if (mode)'); R = b[a:e]
OLDU = "    u1 = u0 + ((lc - fc + 1) * size - 2);\n"
OLDV = "    v1 = v0 + ((lr - fr + 1) * size - 2);\n"
assert OLDU in R and OLDV in R
U = {
 'u0': OLDU,
 'u_mset': "    u1 = u0; u1 += (lc - fc + 1) * size - 2;\n",
 'u_mset2': "    u1 = (lc - fc + 1) * size - 2; u1 += u0;\n",
 'u_h': "    { int h = (lc - fc + 1) * size; u1 = u0 + (h - 2); }\n",
 'u_dist': "    u1 = u0 + ((lc - fc) * size + size - 2);\n",
 'u_rev': "    u1 = ((lc - fc + 1) * size - 2) + u0;\n",
 'u_w': "    w = (lc - fc + 1) * size - 2; u1 = u0 + w;\n",
 'u_m2': "    u1 = u0 + ((lc - fc + 1) * size + -2);\n",
}
V = {
 'v0': OLDV,
 'v_mset': "    v1 = v0; v1 += (lr - fr + 1) * size - 2;\n",
 'v_mset2': "    v1 = (lr - fr + 1) * size - 2; v1 += v0;\n",
 'v_h': "    { int h = (lr - fr + 1) * size; v1 = v0 + (h - 2); }\n",
 'v_dist': "    v1 = v0 + ((lr - fr) * size + size - 2);\n",
 'v_rev': "    v1 = ((lr - fr + 1) * size - 2) + v0;\n",
 'v_w': "    w = (lr - fr + 1) * size - 2; v1 = v0 + w;\n",
 'v_m2': "    v1 = v0 + ((lr - fr + 1) * size + -2);\n",
}
out = {}
for ku, u in U.items():
    for kv, v in V.items():
        out[ku + '_' + kv] = R.replace(OLDU, u).replace(OLDV, v)
json.dump(out, open(sys.argv[2], 'w'))
print(len(out))
