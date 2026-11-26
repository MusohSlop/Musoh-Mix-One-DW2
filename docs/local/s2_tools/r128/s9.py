import itertools
H = '    { register unsigned short h_ asm("$17") = u0 << 4; /* FAKEMATCH */ sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = h_; }\n'
U = '    u1 = (lc - fc + 1) * size - 2; u1 += u0;\n'
V = '    v1 = (lr - fr + 1) * size - 2; v1 += v0;\n'
def F(x, a, b, k):
    return [None, '    { int t%s = %s * size - 2; %s = %s + t%s; }\n' % (x, b, x, a, x),
            '    %s = %s + ({ int t_ = %s * size - 2; __asm__("" : "+r"(t_)); t_; }); /* FAKEMATCH */\n' % (x, a, b),
            '    %s = %s * size - 2; %s = %s + %s;\n' % (x, b, x, a, x)][k]
VARIANTS = {}
for h, uf, vf in itertools.product(('$17', '$5', '$6', None), range(4), range(4)):
    r = []
    if h != '$17': r.append((H, H.replace('$17', h) if h else '    sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0 << 4;\n'))
    if uf: r.append((U, F('u1', 'u0', '(lc - fc + 1)', uf)))
    if vf: r.append((V, F('v1', 'v0', '(lr - fr + 1)', vf)))
    VARIANTS['h%su%dv%d' % ((h or 'n').strip('$'), uf, vf)] = r
