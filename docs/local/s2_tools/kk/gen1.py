import json, itertools
L = {'L0': 'left = gScreenX + kc.x + kc.cursor_x + kc.last_x * kc.moji_w;',
     'L1': 'left = gScreenX + kc.x + kc.last_x * kc.moji_w + kc.cursor_x;'}
T = {'T0': 'top = gScreenY + kc.y + kc.cursor_y + kc.moji_h * kc.last_y / gResV_div;',
     'T1': 'top = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div + kc.cursor_y;',
     'T2': 'top = gScreenY + kc.y + kc.moji_h * kc.last_y / gResV_div + kc.cursor_y;'}
R = 'right = (kc.offset_x - kc.last_x) * kc.moji_w + left;'
B = {'B0': 'bottom = (1 + kc.offset_y - kc.last_y) * (kc.moji_w / gResV_div) + top;',
     'B1': 'bottom = (kc.offset_y - kc.last_y + 1) * (kc.moji_w / gResV_div) + top;'}
Z = ''.join('    sprite->vertex[%d].xyz.z = 0xffff;\n' % i for i in range(4))
REST = '''    id = kc.sp_enabled;
    sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = left << 4;
    sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = top << 4;
    sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = right << 4;
    sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = bottom << 4;
    first = kc.sprite[id].first; last = kc.sprite[id].last;
    { int size = GLYPH_SIZE; int fr, fc, lr, lc;
  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;
  v0 = fr * size + 1; u0 = fc * size + 1;
  v1 = ((lr - fr + 1) * size - 2) + v0; u1 = ((lc - fc + 1) * size - 2) + u0; }
    sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0 << 4; sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1 << 4; sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0 << 4; sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1 << 4;

'''
ORD = {'ltrb': 'LTRB', 'tlrb': 'TLRB', 'ltbr': 'LTBR', 'tlbr': 'TLBR'}
V = {}
for (ln, l), (tn, t), (bn, b), (on, o), zp in itertools.product(L.items(), T.items(), B.items(), ORD.items(), ['za', 'zb']):
    m = {'L': l, 'T': t, 'R': R, 'B': b}
    body = ''.join('    %s\n' % m[c] for c in o)
    body = (Z + body if zp == 'zb' else body + Z) + REST
    V['%s%s%s_%s_%s' % (ln, tn, bn, on, zp)] = body
json.dump(V, open('v1.json', 'w'))
print(len(V))
