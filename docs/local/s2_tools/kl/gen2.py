import json
V1 = json.load(open('v1.json'))
V = {}
for k in ('pre_a07', 'pre_a09', 'top_a06', 'top_a08'):
    L = V1[k].split('\n')
    for v in ('q', 'top', 'left', 'right', 'bottom', 'ly'):
        for i in range(len(L)):
            s = L[i].strip()
            if not s or s.startswith('{') or s == '}': continue
            # only after v is assigned
            pre = '\n'.join(L[:i + 1])
            if (v + ' =') not in pre and not (v == 'ly' and 'ly' in pre): continue
            M = L[:i + 1] + ['    __asm__("" : "+r"(%s)); /* FAKEMATCH */' % v] + L[i + 1:]
            V['%s_%s%02d' % (k, v, i)] = '\n'.join(M)
json.dump(V, open('v2.json', 'w')); print(len(V))
