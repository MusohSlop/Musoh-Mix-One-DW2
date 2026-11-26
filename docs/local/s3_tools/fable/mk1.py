import re,sys
s=open('/home/dw2/dw2-cache/fable/jm0.c').read()
a=s.index('    right = (kc.offset_x'); b=s.index('    first = kc.sprite[id].first')
K1='''    { unsigned int left_gs = left << 4, top_gs = top << 4;
      unsigned int right_gs = ((kc.offset_x - kc.last_x) * kc.moji_w + left) << 4;
      unsigned int bottom_gs = ((kc.offset_y - kc.last_y + 1) * (kc.moji_w / gResV_div) + top) << 4;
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
'''
K2='''    { unsigned int left_gs = left << 4, top_gs = top << 4;
    right = (kc.offset_x - kc.last_x) * kc.moji_w + left;
    bottom = (kc.offset_y - kc.last_y + 1) * (kc.moji_w / gResV_div) + top;
    sprite->vertex[0].xyz.z = 0xffff;
    sprite->vertex[1].xyz.z = 0xffff;
    sprite->vertex[2].xyz.z = 0xffff;
    sprite->vertex[3].xyz.z = 0xffff;
    id = kc.sp_enabled;
    sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = left_gs;
    sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = top_gs;
    sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = right << 4;
    sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = bottom << 4;
    }
'''
open('/home/dw2/dw2-cache/fable/k1.c','w').write(s[:a]+K1+s[b:])
open('/home/dw2/dw2-cache/fable/k2.c','w').write(s[:a]+K2+s[b:])
