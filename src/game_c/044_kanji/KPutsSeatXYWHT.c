#include "044_kanji.h"

int KPutsSeatXYWHT(int x, int y, int w, int h, int type)
{
    int i;

    i = 0;
    do {
        if (!kc.seat[i].used)
            break;
        i++;
    } while (i < 4);
    if (i < 4)
        return KPutsSeatSub(i, x, (y - 16) / gResV_div, w, (h + 32) / gResV_div, type);
    return 4;
}
