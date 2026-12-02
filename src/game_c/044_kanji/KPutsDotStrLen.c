/* US-only (SLUS_200.79 0x2607a8): the Japanese build has no proportional ASCII glyphs. */
#include "044_kanji.h"

#if DW2_REGION >= DW2_REGION_US
/* 12-byte ASCII cell table (KMakeSp): u, v and the glyph width, indexed by c - 32. */
typedef struct { int u, v, w; } AsciiCell;
extern AsciiCell gAsciiCell[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned char ToUpper(unsigned char);   /* as defined */
#else
extern int ToUpper(unsigned char);
#endif

#if DW2_REGION >= DW2_REGION_EU
/* Europe: 8-bit codes; 32..125 and the accented letters 177..196 (cells 94..113), as in mojidumewx. */
static __inline__ int AsciiValid(unsigned char c)
{
    if ((c >= 32 && c <= 125) || (c >= 177 && c <= 196))
        return 1;
    return 0;
}

static __inline__ int GlyphAdvance(short c)
{
    unsigned char ch = c;

    if (AsciiValid(ch)) {
        unsigned char i = ch - 32;
        int cell = i <= 93 ? ch - 32 : ch - 83;
        return gAsciiCell[cell].w * (int)kc.moji_w / 22 + 2;
    }
    return 0;
}
#else
/* mojidumewx: pen advance of one ASCII glyph. */
static __inline__ int GlyphAdvance(int c)
{
    unsigned char i = c - 32;

    if (i < 96)
        return gAsciiCell[i].w * (int)kc.moji_w / 22 + 2;
    return 0;
}
#endif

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
