#include "098_feffect.h"

unsigned int *CEffect2D::ResetFrameBuffGSReg(unsigned int *pkt)
{
    u64 *p;

    *pkt++ = 0x10000003;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000003;
    p = (u64 *)pkt;
    p[0] = 0x1000000000008002ULL;
    p[1] = 14;
    p[2] = 0x5004b;
    p[3] = 71;
    p[4] = 0x100008c;
    p[5] = 78;
    return (unsigned int *)(p + 6);
}
