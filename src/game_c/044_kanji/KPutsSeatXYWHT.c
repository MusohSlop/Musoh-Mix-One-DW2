#include "044_kanji.h"

static __inline__ int KSeatFindFree(void)
{
    int i;

    i = 0;
    do {
        if (!kc.seat[i].used)
            return i;
        i++;
    } while (i < 4U);
    return 4;
}

int KPutsSeatXYWHT(int x, int y, int w, int h, int type)
{
    int i = KSeatFindFree();

    if (i >= 4)
        return 4;
    return KPutsSeatSub(i, x, (y - 16) / gResV_div, w, (h + 32) / gResV_div, type);
}
