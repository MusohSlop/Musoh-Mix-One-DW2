import itertools
s=open('/home/dw2/dw2-cache/fable/k1.c').read()
a=s.index('    left = gScreenX'); b=s.index('    if (mode)')
def body(wh_before=True, uvorder='yx', whuv_before=True, zpos='z_id_xy', decl='gs'):
    X='    x = gScreenX + kc.x + kc.last_x * kc.moji_w + kc.cursor_x;\n    y = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div + kc.cursor_y;\n'
    WH='    w = (kc.offset_x - kc.last_x) * kc.moji_w;\n    h = (kc.offset_y - kc.last_y + 1) * (kc.moji_w / gResV_div);\n'
    GS='    { unsigned int x0 = x << 4, y0 = y << 4;\n%s      unsigned int x1 = (x + w) << 4, y1 = (y + h) << 4;\n'
    Z='    sprite->vertex[0].xyz.z = 0xffff;\n    sprite->vertex[1].xyz.z = 0xffff;\n    sprite->vertex[2].xyz.z = 0xffff;\n    sprite->vertex[3].xyz.z = 0xffff;\n'
    ID='    id = kc.sp_enabled;\n'
    XY='    sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = x0;\n    sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = y0;\n    sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = x1;\n    sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = y1;\n    }\n'
    o = X + (WH if wh_before else '') + GS % ('' if wh_before else WH)
    o += Z + ID + XY
    o += '    first = kc.sprite[id].first; last = kc.sprite[id].last;\n    { int size = GLYPH_SIZE; int fr, fc, lr, lc;\n  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;\n'
    XU='  x = fc * size + 1;\n'; YU='  y = fr * size + 1;\n'
    o += (YU+XU if uvorder=='yx' else XU+YU)
    WHU='  w = (lc - fc + 1) * size - 2;\n  h = (lr - fr + 1) * size - 2;\n'
    o += (WHU if whuv_before else '') + '  { unsigned int u0 = x << 4, v0 = y << 4;\n' + ('' if whuv_before else WHU) + '    unsigned int u1 = (x + w) << 4, v1 = (y + h) << 4;\n'
    o += '    sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0; sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1; sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0; sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1;\n  } }\n\n'
    return o
n=0
for wb, uo, wub in itertools.product([True, False], ['yx', 'xy'], [True, False]):
    t=s[:a]+body(wb,uo,wub)+s[b:]
    t=t.replace('    int left, top, right, bottom;\n','    int x, y, w, h;\n').replace('int first, last; int u0, v0, u1, v1;','int first, last;')
    name='k4_%d%s%d' % (wb, uo, wub)
    open('/home/dw2/dw2-cache/fable/%s.c' % name,'w').write(t)
