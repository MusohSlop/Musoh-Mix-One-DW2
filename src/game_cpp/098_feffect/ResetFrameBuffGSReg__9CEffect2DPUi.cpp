#include "098_feffect.h"
#include "region.h"

/* EU (SLES_500.57): ZBUF base page: PAL buffers are 640x512 (2 * 0xa0000 / 8K = 0xa0; US/JP 0x8c). */
#if DW2_REGION >= DW2_REGION_EU
#define FEFFECT_ZBP 0xa0
#elif DW2_REGION >= DW2_REGION_US
#define FEFFECT_ZBP 0x8c
#else
#define FEFFECT_ZBP 0x8c
#endif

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
    p[4] = (0x1000000 | FEFFECT_ZBP);
    p[5] = 78;
    return (unsigned int *)(p + 6);
}
