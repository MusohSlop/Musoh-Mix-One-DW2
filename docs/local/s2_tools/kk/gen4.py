import json, itertools
exec(open('gen3.py').read().split('V = {}')[0])
UVB = ('    { int size = GLYPH_SIZE; int fr, fc, lr, lc;\n  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;\n' +
       ''.join('    %s\n' % ST[c] for c in 'ABDCbdca') + '    }\n')
def forms(W):
    m = 'w' if W else 'kc.moji_w'
    return {'W': 'w = kc.moji_w;', 'L': 'left = gScreenX + kc.x + kc.last_x * %s + kc.cursor_x;' % m,
            'T': 'top = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div + kc.cursor_y;',
            'R': 'right = (kc.offset_x - kc.last_x) * %s + left;' % m, 'Q': 'q = %s / gResV_div;' % m,
            'B': 'bottom = (kc.offset_y - kc.last_y + 1) * q + top;', 'b': 'bottom = (kc.offset_y - kc.last_y + 1) * (%s / gResV_div) + top;' % m,
            'Z': Z.strip('\n').replace('\n', '\n')}
V = {}
for W in (0, 1):
    for qb in ('QB', 'b'):
        items = ('W' if W else '') + 'LTR' + qb + 'Z'
        dep = [('L', 'R'), ('T', 'B'), ('Q', 'B'), ('T', 'b'), ('W', 'L'), ('W', 'R'), ('W', 'Q'), ('W', 'b')]
        for p in itertools.permutations(items):
            if any(a in p and b in p and p.index(a) > p.index(b) for a, b in dep): continue
            if p.index('Z') not in (0, len(p) - 1, 2): continue
            f = forms(W)
            body = '    { int w, q;\n' + ''.join('    %s\n' % f[c] for c in p) + '    }\n' + HEADXY + UVB
            V['p%d_%s' % (W, ''.join(p))] = body
json.dump(V, open('v4.json', 'w')); print(len(V))
