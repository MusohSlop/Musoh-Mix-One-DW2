import json, itertools
exec(open('gen1.py').read().split('ORD =')[0])
UV0 = '''  v0 = fr * size + 1; u0 = fc * size + 1;
  v1 = ((lr - fr + 1) * size - 2) + v0; u1 = ((lc - fc + 1) * size - 2) + u0; }'''
U = {'U0': UV0,
 'U1': '''  v0 = fr * size + 1; u0 = fc * size + 1;
  v1 = v0 + ((lr - fr + 1) * size - 2); u1 = u0 + ((lc - fc + 1) * size - 2); }''',
 'U2': '''  v0 = fr * size + 1; u0 = fc * size + 1;
  v1 = v0 + (lr - fr + 1) * size - 2; u1 = u0 + (lc - fc + 1) * size - 2; }''',
 'U3': '''  v0 = fr * size + 1; u0 = fc * size + 1;
  v1 = v0 + (lr - fr + 1) * size - 2; u1 = u0 + (lc - fc + 1) * size - 2; }'''.replace('size', 'GLYPH_SIZE'),
 'U4': '''  u0 = fc * size + 1; v0 = fr * size + 1;
  u1 = u0 + (lc - fc + 1) * size - 2; v1 = v0 + (lr - fr + 1) * size - 2; }''',
 'U5': '''  v0 = fr * size + 1; u0 = fc * size + 1;
  v1 = v0 + (lr - fr + 1) * size - 2; u1 = u0 + (lc - fc + 1) * size - 2; }'''.replace('v0 = fr * size + 1; u0 = fc * size + 1;', 'v0 = 1 + fr * size; u0 = 1 + fc * size;'),
}
V = {}
for (ln, l), (tn, t), (bn, b), (un, u) in itertools.product(L.items(), T.items(), B.items(), U.items()):
    body = ''.join('    %s\n' % x for x in (l, t, R, b)) + Z + REST.replace(UV0, u)
    V[ln + tn + bn + un] = body
json.dump(V, open('v2.json', 'w')); print(len(V))
