#include "256_disp.h"

QWORD *setGIFtag(QWORD *p, long regs, int nreg, int flg, int prim, int pre, int eop, int nloop)
{
    p->d0 = eop << 15 | nloop;
    p->d1 = pre << 14 | prim << 15 | flg << 26 | nreg << 28;
    p->a0 = (int)(regs & 0xffffffff);
    p->a1 = (int)(regs >> 32);
    return p + 1;
}
