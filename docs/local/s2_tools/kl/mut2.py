import re, random
_old_mutate = mutate
FIELDS = ['x', 'y', 'cursor_x', 'cursor_y', 'offset_x', 'offset_y', 'last_x', 'last_y', 'moji_w', 'moji_h']
def mutate(lines):
    k = random.random()
    if k < 0.15:
        L = lines[:]
        occ = [(j, m.start(), m.group(0)) for j, l in enumerate(L) if 'FAKEMATCH' not in l or 'kc.' in l
               for m in re.finditer(r'(?<![\w(])kc\.(%s)\b(?!\s*=[^=])' % '|'.join(FIELDS), l)]
        if not occ: return None
        j, s, g = random.choice(occ)
        n = random.choice((1, 1, 2))
        rep = '({ int t_ = %s; %s t_; })' % (g, '__asm__("" : "+r"(t_)); ' * n)
        L[j] = L[j][:s] + rep + L[j][s + len(g):]
        if '/* FAKEMATCH */' not in L[j]: L[j] = L[j].rstrip('\n') + ' /* FAKEMATCH */\n'
        return L
    if k < 0.25:
        L = lines[:]; i = random.randrange(len(L) + 1); e = random.choice(EXPR)
        for v in VARS:
            if re.search(r'\b%s\b' % v, e) and not e.startswith('kc') and not assigned(L, i, v): return None
        L.insert(i, '    { int t, dmy; __asm__("" : "=r"(t) : "r"(%s)); dmy = 1 / t; } /* FAKEMATCH */\n' % e)
        return L
    return _old_mutate(lines)
