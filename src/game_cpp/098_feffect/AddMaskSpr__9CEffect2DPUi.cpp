#include "098_feffect.h"

unsigned int *CEffect2D::AddMaskSpr(unsigned int *pkt)
{
    u64 *p;
    unsigned int z = (unsigned int)g_pDisplayInfo->fHeight;
    int i;

    *pkt++ = 0x10000004;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000004;
    p = (u64 *)pkt;
    p[0] = 0x3003400000008001ULL;
    p[1] = 0x441;
    pkt = (unsigned int *)(p + 2);
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = 128;
    for (i = 0; i < 2; i++) {
        *pkt++ = uiMaskTop[i][0] << 4;
        *pkt++ = (uiMaskTop[i][1] << 4) - _nHalfOffset;
        *pkt++ = z;
        *pkt++ = 0;
    }
    *pkt++ = 0x10000004;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000004;
    p = (u64 *)pkt;
    p[0] = 0x3003400000008001ULL;
    p[1] = 0x441;
    pkt = (unsigned int *)(p + 2);
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = 128;
    for (i = 0; i < 2; i++) {
        *pkt++ = uiMaskBottom[i][0] << 4;
        *pkt++ = (uiMaskBottom[i][1] << 4) - _nHalfOffset;
        *pkt++ = z;
        *pkt++ = 0;
    }
    return pkt;
}
