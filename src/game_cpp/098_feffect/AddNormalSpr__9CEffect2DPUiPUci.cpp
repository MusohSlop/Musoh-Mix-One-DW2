#include "098_feffect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

unsigned int *CEffect2D::AddNormalSpr(unsigned int *pkt, unsigned char *rgba, int blend)
{
    u64 *p;
    unsigned int z = (unsigned int)g_pDisplayInfo->fHeight;
    int i;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the sprite recorded into the opening's list (port/include/dw2_draw2d.h): SPRITE, textured, blended or not, by
       texels; RGBAQ, then UV and XYZF2 of two corners */
    (void)p;
    d2_list_begin();
    d2_direct();
    d2_tag(1, blend ? 0x156 : 0x046);
    d2_p_rgba(rgba[0], rgba[1], rgba[2], rgba[3]);
    for (i = 0; i < 2; i++) {
        d2_p_uv(uiFlushUV[i][0] << 4, uiFlushUV[i][1] << 4);
        d2_p_xyzf(uiBordPos[i * 2] << 4, (uiBordPos[i * 2 + 1] << 4) - _nHalfOffset, z, 0);
    }
    d2_tag_end();
    d2_list_end(pkt);
    return pkt;
#else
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
#endif
}
