#include "098_feffect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif
#include "region.h"

/* EU (SLES_500.57): ZBUF base page: PAL buffers are 640x512 (2 * 0xa0000 / 8K = 0xa0; US/JP 0x8c). */
#if DW2_REGION >= DW2_REGION_EU
#define FEFFECT_ZBP 0xa0
#elif DW2_REGION >= DW2_REGION_US
#define FEFFECT_ZBP 0x8c
#else
#define FEFFECT_ZBP 0x8c
#endif

unsigned int *CEffect2D::SetFrameBuffGSReg(unsigned int *pkt)
{
    u64 *p;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {
        d2_u64 q[8];
        q[0] = 68;
        q[1] = 66;
        q[2] = 0x50042;
        q[3] = 71;
        q[4] = 96;
        q[5] = 20;
        q[6] = (0x101000000ULL | FEFFECT_ZBP);
        q[7] = 78;
        (void)p;
        d2_list_ads(pkt, q, 4);     /* (PC: recorded into the opening's list: port/include/dw2_draw2d.h) */
        return pkt;
    }
#else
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
    p[8] = (0x101000000ULL | FEFFECT_ZBP);
    p[9] = 78;
    return (unsigned int *)(p + 10);
#endif
}
