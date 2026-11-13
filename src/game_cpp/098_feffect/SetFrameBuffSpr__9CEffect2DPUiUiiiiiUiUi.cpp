#include "098_feffect.h"

unsigned int *CEffect2D::SetFrameBuffSpr(unsigned int *pkt, unsigned int addr, int x0, int y0, int x1, int y1,
                                         unsigned int z, unsigned int alpha)
{
    u64 *p;

    pkt = SetFrameBuffTexReg(pkt, addr);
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
}
