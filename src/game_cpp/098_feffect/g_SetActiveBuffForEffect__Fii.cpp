#include "098_feffect.h"
#include "region.h"

/* EU (SLES_500.57): PAL 640x512 16-bit frame buffer, so the second buffer
   starts at 0xa0000 (US/JP 640x448: 0x8c000). */
#if DW2_REGION >= DW2_REGION_EU
#define FEFFECT_BUFF1 0xa0000
#elif DW2_REGION >= DW2_REGION_US
#define FEFFECT_BUFF1 0x8c000
#else
#define FEFFECT_BUFF1 0x8c000
#endif

void g_SetActiveBuffForEffect(int half, int buff)
{
    _nHalfOffset = half ? 0 : 8;
    _nActiveBuff = buff ? 0 : FEFFECT_BUFF1;
}
