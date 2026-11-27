#include "044_kanji.h"

#if DW2_REGION >= DW2_REGION_US
/* US: proportional ASCII; the width of a line is the sum of the glyph advances (KPutsMain). */
typedef struct { int u, v, w; } AsciiCell;
extern AsciiCell gAsciiCell[];
extern unsigned char ToUpper(unsigned char);
#if DW2_REGION >= DW2_REGION_EU
extern int KPutsDotStrLen(char *);
#endif

static __inline__ int KMojiWidth(int c)
{
    unsigned char i = c - 32;

    if (i < 96)
        return gAsciiCell[i].w * (int)kc.moji_w / 22 + 2;
    return 0;
}

void KWindowCentering(char *text)
{
    int len, cols, rows, n;
    char *p;

    kc.cursor_x = 0;
    kc.cursor_y = 0;
    if (kc.centering) {
#if DW2_REGION >= DW2_REGION_EU
        len = KPutsDotStrLen(text);
#else
        len = 0;
        for (p = text; *p; p++) {
            if (*p == 0x1b) {
                switch (ToUpper(p[1])) {
                case 'B':
                case 'C':
                case 'F':
                    p += 2;
                    break;
                }
            } else
                len += KMojiWidth(*p);
        }
#endif
        cols = kc.win_w;
        if (cols <= 0)
            cols = 1;
        if (len < cols) {
            n = (cols - len) / 2;
            kc.cursor_x = n;
        }
        n = (len + cols - 1) / cols;
        rows = kc.moji_h;
        if (rows <= 0)
            rows = 1;
        rows = kc.win_h / rows;
        rows = rows > 0 ? rows : 1;
        if (n < rows) {
            n = (rows - n) * (int)kc.moji_h / 2;
            kc.cursor_y = n / gResV_div;
        }
    }
}
#else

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
#endif
