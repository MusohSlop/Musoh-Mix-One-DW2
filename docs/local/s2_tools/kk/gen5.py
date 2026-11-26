import json
V0 = json.load(open('v4.json')); V = {}
for k, body in V0.items():
    for pos in ('first', 'afterT'):
        b = body.replace('{ int w, q;', '{ int w, q, ly;').replace('kc.last_y * kc.moji_h', 'ly * kc.moji_h').replace('kc.offset_y - kc.last_y + 1', 'kc.offset_y - ly + 1')
        if pos == 'first': b = b.replace('{ int w, q, ly;\n', '{ int w, q, ly;\n    ly = kc.last_y;\n')
        else: b = b.replace('    top = gScreenY', '    ly = kc.last_y;\n    top = gScreenY')
        V['%s_%s' % (k, pos)] = b
json.dump(V, open('v5.json', 'w')); print(len(V))
