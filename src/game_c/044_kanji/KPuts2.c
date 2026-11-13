#include "044_kanji.h"

static __inline__ void KWindowPosInline(int x, int y)
{
    kc.x = x;
    kc.y = y / gResV_div;
    kc.cursor_x = 0;
    kc.cursor_y = 0;
    kc.offset_x = 0;
    kc.offset_y = 0;
}

int KPuts2(char *text, int limit)
{
    KWindowPosInline(kc.x, kc.y * gResV_div);
    KWindowCentering(text);
    return KPutsMain(text, 0, limit);
}
