BASE = '/home/dw2/dw2-cache/fable/k1.c'
L = '    left = gScreenX + kc.x + kc.last_x * kc.moji_w + kc.cursor_x;\n'
T = '    top = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div + kc.cursor_y;\n'
V = {
 'base': [],
 'l_acc': [(L, '    left = gScreenX + kc.x; left += kc.last_x * kc.moji_w; left += kc.cursor_x;\n')],
 'l_bx': [(L, '    { int bx = gScreenX + kc.x + kc.last_x * kc.moji_w; left = bx + kc.cursor_x; }\n')],
 'l_cxfirst': [(L, '    left = kc.cursor_x + (gScreenX + kc.x + kc.last_x * kc.moji_w);\n')],
 'l_cxvar': [(L, '    left = kc.cursor_x; left = gScreenX + kc.x + kc.last_x * kc.moji_w + left;\n')],
 'l_cxvar2': [(L, '    left = kc.cursor_x; left += gScreenX + kc.x + kc.last_x * kc.moji_w;\n')],
 'lt_acc': [(L, '    left = gScreenX + kc.x; left += kc.last_x * kc.moji_w; left += kc.cursor_x;\n'), (T, '    top = gScreenY + kc.y; top += kc.last_y * kc.moji_h / gResV_div; top += kc.cursor_y;\n')],
 'lt_xy': [(L, ''), (T, '    { int x = gScreenX + kc.x, y = gScreenY + kc.y; x += kc.last_x * kc.moji_w; y += kc.last_y * kc.moji_h / gResV_div; left = x + kc.cursor_x; top = y + kc.cursor_y; }\n')],
 'lt_xy2': [(L, ''), (T, '    { int x = gScreenX + kc.x + kc.last_x * kc.moji_w, y = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div; left = x + kc.cursor_x; top = y + kc.cursor_y; }\n')],
 't_first': [(L, ''), (T, T + L)],
 'gs_inline': [('left_gs = left << 4, top_gs = top << 4;', 'left_gs, top_gs; left_gs = left << 4; top_gs = top << 4;')],
}
