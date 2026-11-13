#include "044_kanji.h"

int KPutsSeat(int seat)
{
    return KPutsSeatSub(seat, 0, 320 / gResV_div, 640, (kc.moji_h + 32) / gResV_div, 16);
}
