#include "044_kanji.h"

enum {
    STANDARD_PUT_TYPE = 0,
    STANDARD_PUT_MODE = 1,
    STANDARD_WINDOW_WIDTH = 640,
    STANDARD_CELL_SIZE = 28,
    STANDARD_WINDOW_TOP = 336,
    STANDARD_FOREGROUND_COLOR = 15,
    STANDARD_BACKGROUND_COLOR = 0
};

void KPutsStandard(void)
{
    unsigned int width = STANDARD_WINDOW_WIDTH, size = STANDARD_CELL_SIZE;

    kc.put_mode = STANDARD_PUT_MODE;
    kc.put_type = STANDARD_PUT_TYPE;
    kc.centering = 0;
    kc.cursor_x = 0;
    kc.cursor_y = 0;
    kc.win_w = width;
    kc.win_h = size;
    kc.cols = kc.win_w / size;
    kc.rows = kc.win_h / size;
    kc.y = STANDARD_WINDOW_TOP / gResV_div;
    kc.moji_h = size;
    kc.back_color = STANDARD_BACKGROUND_COLOR;
    kc.main_color = STANDARD_FOREGROUND_COLOR;
    kc.x = 0;
    kc.offset_y = 0;
    kc.offset_x = 0;
    kc.frame_color = STANDARD_FOREGROUND_COLOR;
    kc.moji_w = size;
}
