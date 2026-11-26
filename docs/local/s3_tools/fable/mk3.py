s=open('/home/dw2/dw2-cache/fable/k1.c').read()
a=s.index('    left = gScreenX'); b=s.index('    if (mode)')
BODY='''    x = gScreenX + kc.x + kc.last_x * kc.moji_w + kc.cursor_x;
    y = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div + kc.cursor_y;
    { unsigned int left_gs = x << 4, top_gs = y << 4;
      unsigned int right_gs = ((kc.offset_x - kc.last_x) * kc.moji_w + x) << 4;
      unsigned int bottom_gs = ((kc.offset_y - kc.last_y + 1) * (kc.moji_w / gResV_div) + y) << 4;
    sprite->vertex[0].xyz.z = 0xffff;
    sprite->vertex[1].xyz.z = 0xffff;
    sprite->vertex[2].xyz.z = 0xffff;
    sprite->vertex[3].xyz.z = 0xffff;
    id = kc.sp_enabled;
    sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = left_gs;
    sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = top_gs;
    sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = right_gs;
    sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = bottom_gs;
    }
    first = kc.sprite[id].first; last = kc.sprite[id].last;
    { int size = GLYPH_SIZE; int fr, fc, lr, lc;
  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;
  y = fr * size + 1; x = fc * size + 1;
  v1 = y + ((lr - fr + 1) * size - 2); u1 = x + ((lc - fc + 1) * size - 2); }
    sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = x << 4; sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1 << 4; sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = y << 4; sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1 << 4;

'''
s=s[:a]+BODY+s[b:]
s=s.replace('    int left, top, right, bottom;\n','    int x, y;\n').replace('int first, last; int u0, v0, u1, v1;','int first, last; int u1, v1;')
open('/home/dw2/dw2-cache/fable/k3.c','w').write(s)
