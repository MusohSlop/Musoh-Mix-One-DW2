import json, sys, re, itertools
b = open(sys.argv[1]).read()
a = b.index('    KPutsSetRGBAll'); a = b.index('\n', a) + 1; e = b.index('    if (mode)'); R = b[a:e]
L = R.splitlines(True)
def tops(s):
    d = 0; out = []
    for i, c in enumerate(s):
        if c in '({[': d += 1
        elif c in ')}]': d -= 1
        elif c in '+-' and d == 0 and i > 0 and s[i-1] == ' ' and s[i+1] == ' ': out.append(i)
    return out
def splits(line):
    m = re.match(r'(\s*)(left|top|right|bottom|v0|u0|q)\s*=\s*(.*);(.*)$', line.rstrip('\n'))
    if not m: return []
    ind, v, rhs, tail = m.groups(); res = []
    for i in tops(rhs):
        op = rhs[i]; A, B = rhs[:i].strip(), rhs[i+1:].strip()
        if op == '-' and tops(B): continue
        res.append('%s%s = %s; %s %s= %s;%s /* FAKEMATCH */\n' % (ind, v, A, v, op, B, tail.replace('/* FAKEMATCH */', '')))
    return res
cand = [(j, s) for j, l in enumerate(L) for s in splits(l)]
out = {}
for k, (j, s) in enumerate(cand):
    M = L[:]; M[j] = s; out['s%d_%d' % (j, k)] = ''.join(M)
for (k1, (j1, s1)), (k2, (j2, s2)) in itertools.combinations(enumerate(cand), 2):
    if j1 == j2: continue
    M = L[:]; M[j1] = s1; M[j2] = s2; out['d%d_%d' % (k1, k2)] = ''.join(M)
json.dump(out, open(sys.argv[2], 'w')); print(len(cand), len(out))
