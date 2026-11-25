#include "291_mpc.h"

extern _MCFunc _rix[8];
extern _MCFunc _ri0[8];

void _getRef0(_RefImage *ref, int bx, int row, int by, int h, int mvy, int bxy, int mvx, int mvxx, int fld, int sel)
{
    u_long128 *blk;
    int mcidx;
    int idx;
    int n;
    int flagsc;
    _MCArg *ay, *ac;
    int ty, tx, my, mx, off, fy, flags, hc, cy, cx, cmy, cmx, offc, s, cnt;
    u_char *buf, *bufc;
    int ctx;

    n = _mbcont.e[_mbcont.cur].nmc;
    ty = (mvx >> 1) + mvy;
    ay = &_mbcont.e[_mbcont.cur].arg0[n];
    ac = &_mbcont.e[_mbcont.cur].arg1[n];
    blk = _refBlockp;
    if (fld)
        tx = (mvxx >> 1) * 2 + (by + bx) + bxy;
    else
        tx = (mvxx >> 1) + (by + bx) + bxy;
    my = ty >> 4;
    mx = tx >> 4;
    idx = my * ref->mbh + mx;
    ay->shift = ty - (my << 4);
    ay->dst = blk + (row + by) * 2;
    fy = mvx & 1;
    off = tx - (mx << 4);
    flags = mvxx & 1;
    if (flags) {
        if (off + (h << fld) > 15) {
            cnt = (16 >> fld) - (off >> fld) - 1;
            ay->flags = h - cnt;
            ay->count = cnt;
        } else {
            ay->count = h;
            ay->flags = 0;
        }
    } else {
        if (off + (h << fld) > 16) {
            cnt = (16 >> fld) - (off >> fld);
            ay->count = cnt;
            ay->flags = h - cnt;
        } else {
            ay->count = h;
            ay->flags = 0;
        }
    }
    flagsc = sel * 4;
    buf = _mbcont.e[_mbcont.cur].buf + n * 0x600;
    mcidx = flagsc | fy * 2 | flags;
    cnt = 16 << fld;
    ay->stride = cnt;
    ay->src1 = buf + (off * 16 + 0x300);
    ay->src0 = buf + off * 16;

    s = by >> 1;
    cy = mvx / 2;
    cx = mvxx / 2;
    hc = h >> 1;
    ty = (cy >> 1) + (mvy >> 1);
    if (fld)
        ctx = (cx >> 1) * 2 + (s + bx) + (bxy >> 1);
    else
        ctx = (cx >> 1) + (s + bx) + (bxy >> 1);
    cmy = ty >> 3;
    ac->shift = ty - (cmy << 3);
    fy = cy & 1;
    cmx = ctx >> 3;
    flags = cx & 1;
    offc = ctx - (cmx << 3);
    ac->dst = blk + (row + s + 0x20);
    if (flags) {
        if (offc + (hc << fld) > 7) {
            cnt = (8 >> fld) - (offc >> fld) - 1;
            ac->count = cnt;
            ac->flags = hc - cnt;
        } else {
            ac->count = hc;
            ac->flags = 0;
        }
    } else {
        if (offc + (hc << fld) > 8) {
            cnt = (8 >> fld) - (offc >> fld);
            ac->count = cnt;
            ac->flags = hc - cnt;
        } else {
            ac->count = hc;
            ac->flags = 0;
        }
    }
    ac->stride = 8 << fld;
    bufc = buf + ((cmy - my) * 2 + (cmx - mx)) * 0x180;
    ac->src0 = bufc + (offc * 8 + 0x100);
    ac->src1 = bufc + (offc * 8 + 0x400);
    *(u_char **)&_mbcont.e[_mbcont.cur].ref0[n] = (u_char *)(ref->buf + idx * 24);
    _mbcont.e[_mbcont.cur].mc0[n] = _rix[mcidx];
    *(u_char **)&_mbcont.e[_mbcont.cur].ref1[n] = (u_char *)(ref->buf + (idx + ref->mbh) * 24);
    _mbcont.e[_mbcont.cur].mc1[n] = _ri0[flagsc | fy * 2 | flags];
    _mbcont.e[_mbcont.cur].nmc++;
}
