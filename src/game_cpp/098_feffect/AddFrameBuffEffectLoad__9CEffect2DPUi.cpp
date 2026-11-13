#include "098_feffect.h"

unsigned int *CEffect2D::AddFrameBuffEffectLoad(unsigned int *pkt)
{
    return SetFrameBuffSpr(pkt, 0x1a4000, 0, 0, 0, 0, (int)g_pDisplayInfo->fHeight, m_LoadColor[3]);
}
