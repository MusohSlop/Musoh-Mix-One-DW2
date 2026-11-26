import itertools
BASE = '/home/dw2/dw2-cache/fable/k5.c'
Z = '''    sprite->vertex[0].xyz.z = 0xffff;
    sprite->vertex[1].xyz.z = 0xffff;
    sprite->vertex[2].xyz.z = 0xffff;
    sprite->vertex[3].xyz.z = 0xffff;
'''
ID = '    id = kc.sp_enabled;\n'
S = {'L': '    sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = x0;\n', 'T': '    sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = y0;\n',
     'R': '    sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = x1;\n', 'B': '    sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = y1;\n'}
OLD = Z + ID + S['L'] + S['T'] + S['R'] + S['B']
FL = '    first = kc.sprite[id].first; last = kc.sprite[id].last;\n'
V = {'base': []}
for p in itertools.permutations('LTRB'):
    V['o_' + ''.join(p)] = [(OLD, Z + ID + ''.join(S[c] for c in p))]
PV = ''.join('    sprite->vertex[%d].xyz.x = %s;\n    sprite->vertex[%d].xyz.y = %s;\n' % (i, 'x1' if i & 1 else 'x0', i, 'y1' if i & 2 else 'y0') for i in range(4))
PVZ = ''.join('    sprite->vertex[%d].xyz.x = %s;\n    sprite->vertex[%d].xyz.y = %s;\n    sprite->vertex[%d].xyz.z = 0xffff;\n' % (i, 'x1' if i & 1 else 'x0', i, 'y1' if i & 2 else 'y0', i) for i in range(4))
V['pv'] = [(OLD, Z + ID + PV)]
V['pv_idlast'] = [(OLD, Z + PV + ID)]
V['pvz_id'] = [(OLD, PVZ + ID)]
V['id_first'] = [(OLD, ID + Z + S['L'] + S['T'] + S['R'] + S['B'])]
V['z_last'] = [(OLD, ID + S['L'] + S['T'] + S['R'] + S['B'] + Z)]
V['xy_z_id'] = [(OLD, S['L'] + S['T'] + S['R'] + S['B'] + Z + ID)]
# first/last split around stores
V['first_early'] = [(OLD + '    }\n' + FL, Z + ID + '    first = kc.sprite[id].first;\n' + S['L'] + S['T'] + S['R'] + S['B'] + '    }\n    last = kc.sprite[id].last;\n')]
V['fl_early'] = [(OLD + '    }\n' + FL, Z + ID + FL + S['L'] + S['T'] + S['R'] + S['B'] + '    }\n')]
V['fl_beforeB'] = [(OLD + '    }\n' + FL, Z + ID + S['L'] + S['T'] + S['R'] + FL + S['B'] + '    }\n')]
V['first_beforeB'] = [(OLD + '    }\n' + FL, Z + ID + S['L'] + S['T'] + S['R'] + '    first = kc.sprite[id].first;\n' + S['B'] + '    }\n    last = kc.sprite[id].last;\n')]
# no id local: read kc.sp_enabled at the uses
V['noid'] = [(ID, ''), ('kc.sprite[id].first', 'kc.sprite[kc.sp_enabled].first'), ('kc.sprite[id].last', 'kc.sprite[kc.sp_enabled].last'), ('KPutsSpAnimeSet(id,', 'KPutsSpAnimeSet(kc.sp_enabled,')]
# divisions read the fields directly
DV = '  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;\n'
V['direct'] = [(FL, ''), ('int first, last;', ''), (DV, '  fr = kc.sprite[id].first / GLYPH_COLUMNS; fc = kc.sprite[id].first % GLYPH_COLUMNS; lr = kc.sprite[id].last / GLYPH_COLUMNS; lc = kc.sprite[id].last % GLYPH_COLUMNS;\n')]
