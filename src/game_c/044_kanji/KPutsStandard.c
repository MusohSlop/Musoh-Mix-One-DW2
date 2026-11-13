#include "044_kanji.h"

void KPutsStandard(void)
{
    unsigned int w = 640, size = 28;

    kc.put_mode = 1;
    kc.put_type = 0;
    kc.centering = 0;
    kc.cursor_x = 0;
    kc.cursor_y = 0;
    kc.win_w = w;
    kc.win_h = size;
    kc.cols = w / size;
    kc.rows = size / size;
    kc.frame_color = 15;
    kc.moji_h = size;
    kc.main_color = 15;
    kc.back_color = 0;
    kc.moji_w = size;
    kc.field_12e2c = 0;
    kc.offset_y = 0;
    kc.offset_x = 0;
    kc.x = 336 / gResV_div;
}
