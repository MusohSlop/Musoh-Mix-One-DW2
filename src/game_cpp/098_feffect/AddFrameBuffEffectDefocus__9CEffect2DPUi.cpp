#include "098_feffect.h"

unsigned int *CEffect2D::AddFrameBuffEffectDefocus(unsigned int *pkt)
{
    pkt = ChangeFrameBuff(pkt, 0x1a4000);
    pkt = SetFrameBuffSpr(pkt, _nActiveBuff, 0, 0, -160, -56, (int)g_pDisplayInfo->fHeight, 128);
    uiUV[2] = 480;
    uiUV[3] = 168;
    pkt = ChangeFrameBuff(pkt, _nActiveBuff);
    pkt = SetFrameBuffSpr(pkt, 0x1a4000, 0, 0, 0, 0, 8192, 128);
    pkt = SetFrameBuffSpr(pkt, 0x1a4000, 0, 0, 0, 0, 24576, 96);
    uiUV[2] = g_pDisplayInfo->width;
    uiUV[3] = g_pDisplayInfo->height;
    return pkt;
}
