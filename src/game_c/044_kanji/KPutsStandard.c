#include "044_kanji.h"

enum {
    STANDARD_PUT_TYPE = 0,
    STANDARD_PUT_MODE = 1,
    STANDARD_WINDOW_WIDTH = 640,
    STANDARD_CELL_SIZE = 28,
    DEFAULT_CELL_SIZE = 24,
    STANDARD_WINDOW_TOP = 336,
    STANDARD_FOREGROUND_COLOR = 15,
    STANDARD_BACKGROUND_COLOR = 0
};

/* Window of one text line and its character grid; size 0 selects the default cell as in KWindowMojiSize. */
static __inline__ void KWindowGridSet(unsigned int width, unsigned int size)
{
    if (!size)
        size = DEFAULT_CELL_SIZE;
    kc.win_w = width;
    kc.win_h = size;
    kc.cols = kc.win_w / size;
    kc.rows = kc.win_h / size;
}

void KPutsStandard(void)
{
    kc.put_mode = STANDARD_PUT_MODE;
    kc.put_type = STANDARD_PUT_TYPE;
    kc.centering = 0;
    kc.cursor_x = 0;
    kc.cursor_y = 0;
    KWindowGridSet(STANDARD_WINDOW_WIDTH, STANDARD_CELL_SIZE);
    kc.y = STANDARD_WINDOW_TOP / gResV_div;
    kc.main_color = STANDARD_FOREGROUND_COLOR;
    kc.back_color = STANDARD_BACKGROUND_COLOR;
    kc.moji_w = STANDARD_CELL_SIZE;
    kc.x = 0;
    kc.offset_y = 0;
    kc.offset_x = 0;
    kc.moji_h = STANDARD_CELL_SIZE;
    kc.frame_color = STANDARD_FOREGROUND_COLOR;
}
