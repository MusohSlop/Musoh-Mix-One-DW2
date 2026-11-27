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

unsigned int *CEffect2D::AddFrameBuffEffectDefocus(unsigned int *pkt)
{
    pkt = ChangeFrameBuff(pkt, FEFFECT_SAVEBUFF);
#if DW2_REGION >= DW2_REGION_EU
    /* EU: the defocus offsets and UV size come from the display size. */
    pkt = SetFrameBuffSpr(pkt, _nActiveBuff, 0, 0, -((int)g_pDisplayInfo->width / 4), -((int)g_pDisplayInfo->height / 4), (int)g_pDisplayInfo->fHeight, 128);
    uiUV[2] = g_pDisplayInfo->width - (int)g_pDisplayInfo->width / 4;
    uiUV[3] = g_pDisplayInfo->height - (int)g_pDisplayInfo->height / 4;
#elif DW2_REGION >= DW2_REGION_US
    pkt = SetFrameBuffSpr(pkt, _nActiveBuff, 0, 0, -160, -56, (int)g_pDisplayInfo->fHeight, 128);
    uiUV[2] = 480;
    uiUV[3] = 168;
#else
    pkt = SetFrameBuffSpr(pkt, _nActiveBuff, 0, 0, -160, -56, (int)g_pDisplayInfo->fHeight, 128);
    uiUV[2] = 480;
    uiUV[3] = 168;
#endif
    pkt = ChangeFrameBuff(pkt, _nActiveBuff);
    pkt = SetFrameBuffSpr(pkt, FEFFECT_SAVEBUFF, 0, 0, 0, 0, 8192, 128);
    pkt = SetFrameBuffSpr(pkt, FEFFECT_SAVEBUFF, 0, 0, 0, 0, 24576, 96);
    uiUV[2] = g_pDisplayInfo->width;
    uiUV[3] = g_pDisplayInfo->height;
    return pkt;
}
