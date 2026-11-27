/* EU-only (SLES_500.57 0x2d2768): the US/JP builds have no CEffect2D::Init. Europe sets the
   2D effect border, mask and UV globals at run time from the display size (PAL or NTSC). */
#include "region.h"

#if DW2_REGION >= DW2_REGION_EU
#include "098_feffect.h"

extern "C" void Init__9CEffect2D(CEffect2D *self)
{
    int half;

    half = (int)g_pDisplayInfo->width / 2 + 1;
    uiBordPos[0] = g_pDisplayInfo->pad8[0] - half;
    half = (int)g_pDisplayInfo->height / 2 + 1;
    uiBordPos[1] = g_pDisplayInfo->pad8[1] - half;
    uiBordPos[2] = g_pDisplayInfo->pad8[0] + (int)g_pDisplayInfo->width / 2;
    uiBordPos[3] = g_pDisplayInfo->pad8[1] + (int)g_pDisplayInfo->height / 2;
    vcRgba[0] = 128;
    vcRgba[1] = 128;
    vcRgba[2] = 128;
    vcRgba[3] = 32;
    uiUV[0] = 0;
    uiUV[1] = 0;
    uiUV[2] = g_pDisplayInfo->width;
    uiUV[3] = g_pDisplayInfo->height;
    uiFlushUV[0][0] = 0;
    uiFlushUV[0][1] = 0;
    uiFlushUV[1][0] = 256;
    uiFlushUV[1][1] = 256;
    uiMaskTop[0][0] = g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2;
    uiMaskTop[0][1] = g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2;
    uiMaskTop[1][0] = g_pDisplayInfo->pad8[0] + (int)g_pDisplayInfo->width / 2;
    uiMaskTop[1][1] = g_pDisplayInfo->pad8[1] - (int)g_pDisplayInfo->height / 2;
    uiMaskBottom[0][0] = g_pDisplayInfo->pad8[0] - (int)g_pDisplayInfo->width / 2;
    uiMaskBottom[0][1] = g_pDisplayInfo->pad8[1] + (int)g_pDisplayInfo->height / 2;
    uiMaskBottom[1][0] = g_pDisplayInfo->pad8[0] + (int)g_pDisplayInfo->width / 2;
    uiMaskBottom[1][1] = g_pDisplayInfo->pad8[1] + (int)g_pDisplayInfo->height / 2;
}
#endif
