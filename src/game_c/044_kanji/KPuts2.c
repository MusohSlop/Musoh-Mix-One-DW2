#include "044_kanji.h"

#if DW2_REGION < DW2_REGION_US
static __inline__ void KWindowPosInline(int x, int y)
{
    kc.x = x;
    kc.y = y / gResV_div;
    kc.cursor_x = 0;
    kc.cursor_y = 0;
    kc.offset_x = 0;
    kc.offset_y = 0;
}

#endif

int KPuts2(char *text, int limit)
{
#if DW2_REGION >= DW2_REGION_US
    kc.offset_x = kc.x;
    kc.offset_y = kc.y;
    kc.cursor_y = 0;
    kc.cursor_x = 0;
    KWindowCentering(text);
    return KPutsMain(text, 0, limit, 0);
#else
    KWindowPosInline(kc.x, kc.y * gResV_div);
    KWindowCentering(text);
    return KPutsMain(text, 0, limit);
#endif
}
