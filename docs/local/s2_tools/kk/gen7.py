import json, itertools
V6 = json.load(open('v6.json')); base = V6['late0_q0']
a = base.index('    left ='); z = base.index('        sprite->vertex[0].xyz.z')
head = base[:a]; tail = base[z:]
S = {'L': '    left = gScreenX + kc.x + kc.last_x * kc.moji_w + kc.cursor_x;\n', 'T': '    top = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div + kc.cursor_y;\n',
     'R': '    right = (kc.offset_x - kc.last_x) * kc.moji_w + left;\n', 'Q': '    q = kc.moji_w / gResV_div;\n'}
Bq = '    bottom = (kc.offset_y - kc.last_y + 1) * q + top;\n'
V = {}
for p in itertools.permutations('LTRQ'):
    if p.index('L') > p.index('R'): continue
    body = ''.join(S[c] for c in p)
    for zb in ('Z0', 'Z1', 'Z2', 'Z4'):
        t = tail.replace(Bq, '')
        zl = t.split('\n')
        k = int(zb[1]); zl.insert(k, Bq.rstrip('\n'))
        V['%s_%s' % (''.join(p), zb)] = head + body + '\n'.join(zl)
json.dump(V, open('v7.json', 'w')); print(len(V))
