#include "098_feffect.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

unsigned int *CEffect2D::SetFrameBuffSpr(unsigned int *pkt, unsigned int addr, int x0, int y0, int x1, int y1,
                                         unsigned int z, unsigned int alpha)
{
    u64 *p;

    pkt = SetFrameBuffTexReg(pkt, addr);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: the sprite recorded into the opening's list (port/include/dw2_draw2d.h): SPRITE, textured, blended unless
       opaque, by texels; RGBAQ, then UV and XYZF2 of two corners */
    (void)p;
    d2_list_begin();
    d2_direct();
    d2_tag(1, alpha == 128 ? 0x116 : 0x156);
    d2_p_rgba(vcRgba[0], vcRgba[1], vcRgba[2], alpha);
    d2_p_uv(uiUV[0] << 4, uiUV[1] << 4);
    d2_p_xyzf((uiBordPos[0] + x0) << 4, ((uiBordPos[1] + y0) << 4) - _nHalfOffset, z << 4, 0);
    d2_p_uv(uiUV[2] << 4, uiUV[3] << 4);
    d2_p_xyzf((uiBordPos[2] + x1) << 4, ((uiBordPos[3] + y1) << 4) - _nHalfOffset, z << 4, 0);
    d2_tag_end();
    d2_list_end(pkt);
    return pkt;
#else
    *pkt++ = 0x10000006;
    *pkt++ = 0;
    *pkt++ = 0x13000000;
    *pkt++ = 0x50000006;
    p = (u64 *)pkt;
    if (alpha == 128)
        *p++ = 0x508b400000008001ULL;
    else
        *p++ = 0x50ab400000008001ULL;
    *p++ = 0x43431;
    pkt = (unsigned int *)p;
    *pkt++ = vcRgba[0];
    *pkt++ = vcRgba[1];
    *pkt++ = vcRgba[2];
    *pkt++ = alpha;
    *pkt++ = uiUV[0] << 4;
    *pkt++ = uiUV[1] << 4;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = (uiBordPos[0] + x0) << 4;
    *pkt++ = ((uiBordPos[1] + y0) << 4) - _nHalfOffset;
    *pkt++ = z << 4;
    *pkt++ = 0;
    *pkt++ = uiUV[2] << 4;
    *pkt++ = uiUV[3] << 4;
    *pkt++ = 0;
    *pkt++ = 0;
    *pkt++ = (uiBordPos[2] + x1) << 4;
    *pkt++ = ((uiBordPos[3] + y1) << 4) - _nHalfOffset;
    *pkt++ = z << 4;
    *pkt++ = 0;
    return pkt;
#endif
}
