#include "098_feffect.h"

unsigned int *CEffect2D::SetFrameBuffGSReg(unsigned int *pkt)
{
    u64 *p;

    *pkt++ = 0x10000005;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000005;
    p = (u64 *)pkt;
    p[0] = 0x1000000000008004ULL;
    p[1] = 14;
    p[2] = 68;
    p[3] = 66;
    p[4] = 0x50042;
    p[5] = 71;
    p[6] = 96;
    p[7] = 20;
    p[8] = 0x10100008cULL;
    p[9] = 78;
    return (unsigned int *)(p + 10);
}
