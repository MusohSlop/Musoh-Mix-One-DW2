#include "098_feffect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

unsigned int *CEffect2D::AddMaskSpr(unsigned int *pkt)
{
    u64 *p;
    unsigned int z = (unsigned int)g_pDisplayInfo->fHeight;
    int i;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the two masks recorded into the opening's list (port/include/dw2_draw2d.h): SPRITE, untextured; RGBAQ, then
       XYZF2 of two corners, each */
    (void)p;
    d2_list_begin();
    d2_direct();
    d2_tag(1, 0x006);
    d2_p_rgba(0, 0, 0, 128);
    for (i = 0; i < 2; i++)
        d2_p_xyzf(uiMaskTop[i][0] << 4, (uiMaskTop[i][1] << 4) - _nHalfOffset, z, 0);
    d2_tag_end();
    d2_direct();
    d2_tag(1, 0x006);
    d2_p_rgba(0, 0, 0, 128);
    for (i = 0; i < 2; i++)
        d2_p_xyzf(uiMaskBottom[i][0] << 4, (uiMaskBottom[i][1] << 4) - _nHalfOffset, z, 0);
    d2_tag_end();
    d2_list_end(pkt);
    return pkt;
#else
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
#endif
}
