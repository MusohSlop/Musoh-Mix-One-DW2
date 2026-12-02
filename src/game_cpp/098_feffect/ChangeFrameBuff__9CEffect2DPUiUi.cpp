#include "098_feffect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

unsigned int *CEffect2D::ChangeFrameBuff(unsigned int *pkt, unsigned int addr)
{
    u64 *p;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {
        d2_u64 q[2];
        q[0] = (addr >> 13) | 0xa0000;
        q[1] = 76;
        (void)p;
        d2_list_ads(pkt, q, 1);     /* (PC: recorded into the opening's list: port/include/dw2_draw2d.h) */
        return pkt;
    }
#else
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
#endif
}
