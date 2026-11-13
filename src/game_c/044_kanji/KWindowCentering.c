#include "044_kanji.h"

void KWindowCentering(char *text)
{
    unsigned int len, cols, rows, n;

    kc.cursor_x = 0;
    kc.cursor_y = 0;
    if (kc.centering) {
        len = KPutsStrLen(text);
        cols = kc.cols ? kc.cols : 1;
        if (len < cols) {
            n = (cols - len) * kc.moji_w >> 1;
            kc.cursor_x = n;
        }
        n = (len + cols - 1) / cols;
        rows = kc.rows ? kc.rows : 1;
        if (n < rows) {
            n = (rows - n) * kc.moji_h >> 1;
            kc.cursor_y = n / gResV_div;
        }
    }
}
