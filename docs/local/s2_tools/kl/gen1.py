import json, re
src = open('f316.c').read()
a = src.index('    KPutsSetRGBAll'); a = src.index('\n', a) + 1; b = src.index('    if (mode)')
base = src[a:b]
lines = base.split('\n')
V = {}
ASM = '    __asm__("" : "+r"(ly)); /* FAKEMATCH */'
for decl in ('top', 'pre'):
    bb = base.replace('{ int w, q;', '{ int w, q, ly;' + ('\n    ly = kc.last_y;' if decl == 'pre' else ''))
    bb = bb.replace('kc.last_y * kc.moji_h', ('(ly = kc.last_y) * kc.moji_h' if decl == 'top' else 'ly * kc.moji_h'))
    bb = bb.replace('kc.offset_y - kc.last_y', 'kc.offset_y - ly')
    L = bb.split('\n')
    V['%s_none' % decl] = bb
    for i in range(len(L)):
        if L[i].strip().startswith(('left', 'top', '{', 'ly =')) or L[i].strip() == '}' or not L[i].strip(): continue
        M = L[:i + 1] + [ASM] + L[i + 1:]
        V['%s_a%02d' % (decl, i)] = '\n'.join(M)
json.dump(V, open('v1.json', 'w')); print(len(V))
