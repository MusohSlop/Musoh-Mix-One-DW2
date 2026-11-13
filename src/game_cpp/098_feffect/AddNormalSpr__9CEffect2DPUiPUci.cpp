#include "098_feffect.h"

unsigned int *CEffect2D::AddNormalSpr(unsigned int *pkt, unsigned char *rgba, int blend)
{
    u64 *p;
    unsigned int z = (unsigned int)g_pDisplayInfo->fHeight;
    int i;

    *pkt++ = 0x10000006;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000006;
    p = (u64 *)pkt;
    if (blend)
        *p++ = 0x50ab400000008001ULL;
    else
        *p++ = 0x5023400000008001ULL;
    *p++ = 0x43431;
    pkt = (unsigned int *)p;
    *pkt++ = rgba[0];
    *pkt++ = rgba[1];
    *pkt++ = rgba[2];
    *pkt++ = rgba[3];
    for (i = 0; i < 2; i++) {
        *pkt++ = uiFlushUV[i][0] << 4;
        *pkt++ = uiFlushUV[i][1] << 4;
        *pkt++ = 0;
        *pkt++ = 0;
        *pkt++ = uiBordPos[i * 2] << 4;
        *pkt++ = (uiBordPos[i * 2 + 1] << 4) - _nHalfOffset;
        *pkt++ = z;
        *pkt++ = 0;
    }
    return pkt;
}
