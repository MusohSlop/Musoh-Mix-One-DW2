#include "098_feffect.h"

unsigned int *CEffect2D::ResetZTestGSReg(unsigned int *pkt)
{
    u64 *p;

    *pkt++ = 0x10000002;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000002;
    p = (u64 *)pkt;
    p[0] = 0x1000000000008001ULL;
    p[1] = 14;
    p[2] = 0x7004b;
    p[3] = 71;
    return (unsigned int *)(p + 4);
}
