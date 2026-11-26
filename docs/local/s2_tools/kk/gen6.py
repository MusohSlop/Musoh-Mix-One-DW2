import json
V4 = json.load(open('v4.json')); base = V4['p0_LTQRBZ']; V = {}
Bq = '    bottom = (kc.offset_y - kc.last_y + 1) * q + top;\n'
b0 = base.replace(Bq, '')
xy = ['    id = kc.sp_enabled;\n', '    sprite->vertex[2].xyz.x', '    sprite->vertex[1].xyz.y', '    sprite->vertex[3].xyz.x', '    sprite->vertex[3].xyz.y']
for i, anchor in enumerate(xy):
    for qlate in (0, 1):
        b = b0
        if qlate: b = b.replace('    q = kc.moji_w / gResV_div;\n', '')
        ins = (('    q = kc.moji_w / gResV_div;\n' if qlate else '') + Bq)
        b = b.replace(anchor, ins + anchor, 1)
        V['late%d_q%d' % (i, qlate)] = b.replace('    { int w, q;', '    int w, q; {', 1) if False else b
json.dump(V, open('v6.json', 'w')); print(len(V))
