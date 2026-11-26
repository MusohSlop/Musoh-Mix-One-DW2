/* US-only (SLUS_200.79 0x2607a8): the Japanese build has no proportional ASCII glyphs. */
#include "044_kanji.h"

#if DW2_REGION >= DW2_REGION_US
/* 12-byte ASCII cell table (KMakeSp): u, v and the glyph width, indexed by c - 32. */
typedef struct { int u, v, w; } AsciiCell;
extern AsciiCell gAsciiCell[];
extern int ToUpper(unsigned char);

/* mojidumewx: pen advance of one ASCII glyph. */
static __inline__ int GlyphAdvance(int c)
{
    unsigned char i = c - 32;

    if (i < 96)
        return gAsciiCell[i].w * (int)kc.moji_w / 22 + 2;
    return 0;
}

/* Pixel width of a string; ESC B/C/F take two argument bytes, other ESC codes none. */
int KPutsDotStrLen(char *s)
{
    int len = 0;

    while (*s != 0) {
        if (*s == 0x1b) {
            switch (ToUpper(s[1])) {
            case 'B':
            case 'C':
            case 'F':
                s += 2;
                break;
            }
        } else {
            len += GlyphAdvance(*s);
        }
        s++;
    }
    return len;
}
#endif
