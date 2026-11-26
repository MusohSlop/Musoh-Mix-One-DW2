import sys,re
B='/home/dw2/dw2-cache/s2/r127/'
s=open('/home/dw2/wt/s2/src/game_c/044_kanji/KMakeSp.c').read()
a=s.index('    KPutsSetRGBAll'); a=s.index('\n',a)+1; b=s.index('    if (mode)')
R=r'''    {
    register int ly asm("$17");
    register unsigned int p asm("$8");
    register unsigned int xa asm("$4");
    register unsigned int ya asm("$9");
    register unsigned int mw asm("$10");
    register unsigned int lx asm("$14");
    register unsigned int r2 asm("$7");
    register unsigned int cx asm("$6");
    register unsigned int cy asm("$15");
    register unsigned int lm asm("$12");
    register unsigned int ox asm("$2");
    register unsigned int oy asm("$3");
    register unsigned int ky asm("$5");
    ly = kc.last_y;@
    p = kc.moji_h;@
    xa = gScreenX;@
    p = ly * p;@
    ya = gScreenY;@
    p = p / gResV_div;@
    mw = kc.moji_w;@
    lx = kc.last_x;@
    r2 = gResV_div;@
    xa = xa + kc.x;@
    ky = kc.y;@
    cx = kc.cursor_x;@
    ya = ya + ky;@
    ox = kc.offset_x;@
    ox = ox - lx;@
    oy = kc.offset_y;@
    cy = kc.cursor_y;@
    oy = oy - ly;@
    oy = oy + 1;@
    sprite->vertex[0].xyz.z = 0xffff;
    sprite->vertex[1].xyz.z = 0xffff;
    sprite->vertex[2].xyz.z = 0xffff;
    sprite->vertex[3].xyz.z = 0xffff;
    id = kc.sp_enabled;
    ya = ya + p;@
    lm = lx * mw;@
    ya = ya + cy;@
    r2 = mw / r2;@
    xa = xa + lm;@
    cx = xa + cx;@
    sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = cx << 4;
    xa = ox * mw;@
    ox = xa + cx;@
    cx = oy * r2;@
    sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = ya << 4;
    sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = ox << 4;
    oy = cx + ya;@
    sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = oy << 4;
    }
    first = kc.sprite[id].first; last = kc.sprite[id].last;
    { int size = GLYPH_SIZE; int fr, fc, lr, lc;
  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;
  v0 = fr * size + 1; u0 = fc * size + 1;
  v1 = ((lr - fr + 1) * size - 2) + v0; u1 = ((lc - fc + 1) * size - 2) + u0; }
    sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0 << 4; sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1 << 4; sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0 << 4; sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1 << 4;
'''
def asmify(r):
    out=[]
    for l in r.split('\n'):
        if l.endswith('@'):
            l=l[:-1]; v=l.split('=')[0].strip()
            l+=' __asm__("" : "+r"(%s)); /* FAKEMATCH */'%v
        out.append(l)
    return '\n'.join(out)
open(B+'fp1.c','w').write(s[:a]+R.replace('@','')+s[b:])
open(B+'fp2.c','w').write(s[:a]+asmify(R)+s[b:])
