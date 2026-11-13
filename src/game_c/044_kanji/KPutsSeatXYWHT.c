#include "044_kanji.h"

int KPutsSeatXYWHT(int x, int y, int w, int h, int type)
{
    int i, ret;

    i = 0;
    do {
        if (!kc.seat[i].used)
            break;
        i++;
    } while (i < 4U);
    ret = 4;
    if (i < 4)
        ret = KPutsSeatSub(i, x, (y - 16) / gResV_div, w, (h + 32) / gResV_div, type);
    return ret;
}
