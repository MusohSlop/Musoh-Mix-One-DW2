import json, sys, re
b = open(sys.argv[1]).read(); vs = sys.argv[3].split(',')
a = b.index('    KPutsSetRGBAll'); a = b.index('\n', a) + 1; e = b.index('    if (mode)'); R = b[a:e]
L = R.splitlines(True); out = {}
def ok(lines, i, v):
    s = ''.join(lines[:i]); return re.search(r'(?<![\w.])%s\s*[+]?=(?!=)' % v, s) is not None
for v in vs:
    for i in range(1, len(L) + 1):
        if not ok(L, i, v): continue
        M = L[:]; M.insert(i, '    __asm__("" : : "r"(%s)); /* FAKEMATCH */\n' % v)
        # keep braces balanced: only insert where depth of scope declares v (sem check filters failures)
        out['in_%s_%d' % (v, i)] = ''.join(M)
    for j, l in enumerate(L):
        if l.strip() == '__asm__("" : "+r"(%s)); /* FAKEMATCH */' % v:
            M = L[:]; M[j] = '    __asm__("" : : "r"(%s)); /* FAKEMATCH */\n' % v; out['rep_%s_%d' % (v, j)] = ''.join(M)
json.dump(out, open(sys.argv[2], 'w')); print(len(out))
