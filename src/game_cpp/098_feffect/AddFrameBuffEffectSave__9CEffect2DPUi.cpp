#include "098_feffect.h"

unsigned int *CEffect2D::AddFrameBuffEffectSave(unsigned int *pkt)
{
    pkt = ChangeFrameBuff(pkt, 0x1a4000);
    pkt = SetFrameBuffSpr(pkt, _nActiveBuff, 0, 0, 0, 0, (int)g_pDisplayInfo->fHeight, 128);
    return ChangeFrameBuff(pkt, _nActiveBuff);
}
