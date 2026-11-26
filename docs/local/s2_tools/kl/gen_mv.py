import json, sys
b = open(sys.argv[1]).read(); keys = sys.argv[3].split('|')
a = b.index('    KPutsSetRGBAll'); a = b.index('\n', a) + 1; e = b.index('    if (mode)'); L = b[a:e].splitlines(True)
out = {}
for k in keys:
    j = [i for i, l in enumerate(L) if k in l][0]
    for t in range(len(L)):
        if t == j: continue
        M = L[:]; l = M.pop(j); M.insert(t, l); out['mv_%s_%d' % (k[:12].strip().replace(' ', ''), t)] = ''.join(M)
json.dump(out, open(sys.argv[2], 'w')); print(len(out))
