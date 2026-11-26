BASE = '/home/dw2/dw2-cache/fable/k6.c'
BF = 'typedef struct { unsigned int x:16, y:16; unsigned int z:32; } BXYZ;'
SH = 'typedef struct { unsigned short x, y; unsigned int z; } BXYZ;'
FL = '    first = kc.sprite[id].first; last = kc.sprite[id].last;\n'
DV = '  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;\n'
F = 'kc.sprite[id].first'; L = 'kc.sprite[id].last'
def dv(a, b, c, d): return '  fr = %s / GLYPH_COLUMNS; fc = %s %% GLYPH_COLUMNS; lr = %s / GLYPH_COLUMNS; lc = %s %% GLYPH_COLUMNS;\n' % (a, b, c, d)
V = {
 'base': [],
 'sh': [(BF, SH)],
 'sh_direct': [(BF, SH), (FL, ''), (DV, dv(F, F, L, L))],
 'bf_direct': [(FL, ''), (DV, dv(F, F, L, L))],
 'sh_lastdirect': [(BF, SH), (FL, '    first = kc.sprite[id].first;\n'), (DV, dv('first', 'first', L, L))],
 'sh_firstdirect': [(BF, SH), (FL, '    last = kc.sprite[id].last;\n'), (DV, dv(F, F, 'last', 'last'))],
 'sh_fl_split': [(BF, SH), (FL, '    first = kc.sprite[id].first;\n'), (DV, '  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; last = kc.sprite[id].last; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;\n')],
 'bf_fl_split': [(FL, '    first = kc.sprite[id].first;\n'), (DV, '  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; last = kc.sprite[id].last; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;\n')],
 'sh_order2': [(BF, SH), (FL, ''), (DV, '  fr = %s / GLYPH_COLUMNS; lr = %s / GLYPH_COLUMNS; fc = %s %% GLYPH_COLUMNS; lc = %s %% GLYPH_COLUMNS;\n' % (F, L, F, L))],
 'sh_order3': [(BF, SH), (FL, ''), (DV, '  fc = %s %% GLYPH_COLUMNS; fr = %s / GLYPH_COLUMNS; lc = %s %% GLYPH_COLUMNS; lr = %s / GLYPH_COLUMNS;\n' % (F, F, L, L))],
}
