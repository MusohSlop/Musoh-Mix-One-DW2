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

#if DW2_REGION < DW2_REGION_US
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

#endif

void KPutsStandard(void)
{
#if DW2_REGION >= DW2_REGION_US
    unsigned int cell;
    unsigned int width, height, top;

    kc.centering = 0;
    kc.put_mode = STANDARD_PUT_MODE;
    width = 608;
    height = 56;
#if DW2_REGION >= DW2_REGION_EU
    top = 342;
#else
    top = 294;
#endif
    kc.y = top;
    kc.cursor_x = 0;
    kc.cursor_y = 0;
    kc.x = 16;
    cell = STANDARD_CELL_SIZE;
    kc.main_color = STANDARD_FOREGROUND_COLOR;
    kc.back_color = STANDARD_BACKGROUND_COLOR;
    kc.win_w = width;
    kc.win_h = height;
    kc.frame_color = STANDARD_FOREGROUND_COLOR;
    kc.glyph_h = cell;
    kc.moji_w = 16;
    kc.offset_x = 0;
    kc.moji_h = cell;
    kc.offset_y = 0;
#else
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
#endif
}
