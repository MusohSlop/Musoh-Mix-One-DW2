import itertools
HO = '    { register unsigned short h_ asm("$17") = u0 << 4; /* FAKEMATCH */ sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = h_; }\n'
P = ['    u0 = fc * size + 1;\n', '    u1 = (lc - fc + 1) * size - 2; u1 += u0;\n', 'H', '    v1 = (lr - fr + 1) * size - 2; v1 += v0;\n',
     '    sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1 << 4;\n']
HF = [HO, HO.replace('$17', '$5'), '    sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0 << 4;\n']
VARIANTS = {}
for (i, p), k, (j, h) in itertools.product(enumerate(P), (1, 2, 3), enumerate(HF)):
    pp = h if p == 'H' else p
    if i == 4: dev = '    __asm__("" : : "r"(fc)); /* FAKEMATCH */\n' * k  # outside the fc block: skip
    r = []
    if h != HO: r.append((HO, h))
    if i == 4: continue
    r.append((pp, pp + '    __asm__("" : : "r"(fc)); /* FAKEMATCH */\n' * k))
    VARIANTS['p%dk%dh%d' % (i, k, j)] = r
