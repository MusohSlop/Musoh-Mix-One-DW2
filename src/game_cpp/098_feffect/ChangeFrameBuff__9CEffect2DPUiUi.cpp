#include "098_feffect.h"

unsigned int *CEffect2D::ChangeFrameBuff(unsigned int *pkt, unsigned int addr)
{
    u64 *p;

    *pkt++ = 0x10000002;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000002;
    p = (u64 *)pkt;
    p[0] = 0x1000000000008001ULL;
    p[1] = 14;
    p[2] = (addr >> 13) | 0xa0000;
    p[3] = 76;
    return (unsigned int *)(p + 4);
}
