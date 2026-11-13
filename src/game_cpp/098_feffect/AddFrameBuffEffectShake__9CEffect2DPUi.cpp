#include "098_feffect.h"

unsigned int *CEffect2D::AddFrameBuffEffectShake(unsigned int *pkt)
{
    pkt = SetFrameBuffSpr(pkt, _nActiveBuff, 2, 1, -2, -1, (int)g_pDisplayInfo->fHeight, 32);
    return SetFrameBuffSpr(pkt, _nActiveBuff, -2, -1, 2, 1, (int)g_pDisplayInfo->fHeight, 64);
}
