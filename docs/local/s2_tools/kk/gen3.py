import json, itertools
exec(open('gen1.py').read().split('ORD =')[0])
HEADXY = REST.split('    { int size')[0]
ST = {'A': 'v0 = fr * size + 1;', 'B': 'u0 = fc * size + 1;',
      'C': 'v1 = v0 + ((lr - fr + 1) * size - 2);', 'D': 'u1 = u0 + ((lc - fc + 1) * size - 2);',
      'a': 'sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0 << 4;', 'b': 'sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0 << 4;',
      'c': 'sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1 << 4;', 'd': 'sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1 << 4;'}
dep = {'C': 'A', 'a': 'A', 'c': 'C', 'D': 'B', 'b': 'B', 'd': 'D'}
def ok(p): return all(p.index(dep[x]) < p.index(x) for x in dep)
V = {}
for p in itertools.permutations('ABCDabcd'):
    if not ok(p): continue
    p = ''.join(p)
    body = ('    ' + L['L1'] + '\n    ' + T['T1'] + '\n    ' + R + '\n    ' + B['B1'] + '\n' + Z + HEADXY +
            '    { int size = GLYPH_SIZE; int fr, fc, lr, lc;\n  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;\n' +
            ''.join('    %s\n' % ST[c] for c in p) + '    }\n')
    V['o_' + p] = body
json.dump(V, open('v3.json', 'w')); print(len(V))
