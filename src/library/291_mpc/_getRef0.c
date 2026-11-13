#include "291_mpc.h"

extern _MCFunc _rix[8];
extern _MCFunc _ri0[8];

void _getRef0(_RefImage *ref, int bx, int row, int by, int h, int mvy, int bxy, int mvx, int mvxx, int fld, int sel)
{
    u_long128 *blk;
    int n;
    _MCArg *ay, *ac;
    int ty, tx, my, mx, off, idx, flags, flagsc, hc, cy, cx, offc, s, base;
    u_char *buf, *bufc;
    _MbContEntry *e;

    blk = _refBlockp;
    n = _mbcont.e[_mbcont.cur].nmc;
    ay = &_mbcont.e[_mbcont.cur].arg0[n];
    ac = &_mbcont.e[_mbcont.cur].arg1[n];
    ty = (mvx >> 1) + mvy;
    if (fld)
        tx = (mvxx >> 1) * 2 + bxy + (by + bx);
    else
        tx = (mvxx >> 1) + bxy + (by + bx);
    my = ty >> 4;
    mx = tx >> 4;
    ay->shift = ty - (my << 4);
    idx = my * ref->mbh + mx;
    off = tx - (mx << 4);
    flags = mvxx & 1;
    ay->dst = blk + (row + by) * 2;
    if (flags) {
        if (off + (h << fld) < 16) {
            ay->count = h;
            ay->flags = 0;
        } else {
            s = (16 >> fld) - (off >> fld) - 1;
            ay->count = s;
            ay->flags = h - s;
        }
    } else {
        if (off + (h << fld) < 17) {
            ay->count = h;
            ay->flags = 0;
        } else {
            s = (16 >> fld) - (off >> fld);
            ay->count = s;
            ay->flags = h - s;
        }
    }
    flagsc = sel * 4;
    buf = _mbcont.e[_mbcont.cur].buf + n * 0x600;
    ay->stride = 16 << fld;
    ay->src0 = buf + off * 16;
    ay->src1 = buf + off * 16 + 0x300;
    cy = mvx / 2;
    cx = mvxx / 2;
    hc = h >> 1;
    ty = (cy >> 1) + (mvy >> 1);
    if (fld)
        tx = (cx >> 1) * 2 + (bxy >> 1) + ((by >> 1) + bx);
    else
        tx = (cx >> 1) + (bxy >> 1) + ((by >> 1) + bx);
    s = cx & 1;
    ac->shift = ty - ((ty >> 3) << 3);
    offc = tx - ((tx >> 3) << 3);
    ac->dst = blk + (row + (by >> 1)) + 0x20;
    if (s) {
        if (offc + (hc << fld) < 8) {
            ac->count = hc;
            ac->flags = 0;
        } else {
            base = (8 >> fld) - (offc >> fld) - 1;
            ac->count = base;
            ac->flags = hc - base;
        }
    } else {
        if (offc + (hc << fld) < 9) {
            ac->count = hc;
            ac->flags = 0;
        } else {
            base = (8 >> fld) - (offc >> fld);
            ac->count = base;
            ac->flags = hc - base;
        }
    }
    ac->stride = 8 << fld;
    bufc = buf + (((ty >> 3) - my) * 2 + ((tx >> 3) - mx)) * 0x180;
    ac->src0 = bufc + offc * 8 + 0x100;
    ac->src1 = bufc + offc * 8 + 0x400;
    e = &_mbcont.e[_mbcont.cur];
    e->ref0[n] = (u_int)(ref->buf + idx * 24);
    e->mc0[n] = _rix[flagsc | (mvx & 1) * 2 | flags];
    e->ref1[n] = (u_int)(ref->buf + (idx + ref->mbh) * 24);
    e->mc1[n] = _ri0[flagsc | (cy & 1) * 2 | s];
    e->nmc++;
}
