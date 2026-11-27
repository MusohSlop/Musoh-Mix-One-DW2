#include "098_feffect.h"
#include "region.h"

/* EU (SLES_500.57): save buffer = 3 * one PAL 640x512 frame (US/JP 3 * 0x8c000). */
#if DW2_REGION >= DW2_REGION_EU
#define FEFFECT_SAVEBUFF 0x1e0000
#elif DW2_REGION >= DW2_REGION_US
#define FEFFECT_SAVEBUFF 0x1a4000
#else
#define FEFFECT_SAVEBUFF 0x1a4000
#endif

unsigned int *CEffect2D::AddFrameBuffEffectSave(unsigned int *pkt)
{
    pkt = ChangeFrameBuff(pkt, FEFFECT_SAVEBUFF);
    pkt = SetFrameBuffSpr(pkt, _nActiveBuff, 0, 0, 0, 0, (int)g_pDisplayInfo->fHeight, 128);
    return ChangeFrameBuff(pkt, _nActiveBuff);
}
