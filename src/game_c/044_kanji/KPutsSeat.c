#include "044_kanji.h"

int KPutsSeat(int seat)
{
#if DW2_REGION >= DW2_REGION_EU
    return KPutsSeatSub(seat, 0, 326 / gResV_div, 640, (kc.win_h + 32) / gResV_div, 16);
#elif DW2_REGION >= DW2_REGION_US
    return KPutsSeatSub(seat, 0, 278 / gResV_div, 640, (kc.win_h + 32) / gResV_div, 16);
#else
    return KPutsSeatSub(seat, 0, 320 / gResV_div, 640, (kc.moji_h + 32) / gResV_div, 16);
#endif
}
