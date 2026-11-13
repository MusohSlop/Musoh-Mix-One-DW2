#include "098_feffect.h"

unsigned int *CEffect2D::AddFrameBuffEffectScale(unsigned int *pkt)
{
    int i;

    for (i = 0; i < m_nScaleNum; i++)
        pkt = SetFrameBuffSpr(pkt, _nActiveBuff, -i, -i, i, i, (int)g_pDisplayInfo->fHeight, 32);
    return pkt;
}
