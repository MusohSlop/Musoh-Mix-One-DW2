import itertools
UO = '    u1 = (lc - fc + 1) * size - 2; u1 += u0;'
VO = '    v1 = (lr - fr + 1) * size - 2; v1 += v0;'
HO = '    { register unsigned short h_ asm("$17") = u0 << 4; /* FAKEMATCH */ sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = h_; }'
V0O = '    v0 = fr * size + 1;'
U0O = '    u0 = fc * size + 1;'
def forms(x, a, b, c):  # x = u1, a = u0, b = (lc - fc + 1)
    return [None,
            '    { int t%s = %s * size - 2; %s = %s + t%s; }' % (x, b, x, a, x),
            '    %s = %s + ({ int t_ = %s * size - 2; __asm__("" : "+r"(t_)); t_; }); /* FAKEMATCH */' % (x, a, b),
            '    %s = %s * size - 2; %s = %s + %s;' % (x, b, x, a, x)]
UF = forms('u1', 'u0', '(lc - fc + 1)', 0); VF = forms('v1', 'v0', '(lr - fr + 1)', 0)
HF = [None, HO.replace('$17', '$5'), '    sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0 << 4;']
MF = [None, 1]
VARIANTS = {}
for (i, u), (j, v), (k, h), (l, m) in itertools.product(enumerate(UF), enumerate(VF), enumerate(HF), enumerate(MF)):
    r = []
    if u: r.append((UO, u))
    if v: r.append((VO, v))
    if h: r.append((HO, h))
    if m:
        r.append((V0O, '    { register int m_ asm("$9") = fr * size; __asm__("" : "+r"(m_)); v0 = m_ + 1; } /* FAKEMATCH */'))
        r.append((U0O, '    { register int n_ asm("$6") = fc * size; __asm__("" : "+r"(n_)); u0 = n_ + 1; } /* FAKEMATCH */'))
    VARIANTS['u%dv%dh%dm%d' % (i, j, k, l)] = r
