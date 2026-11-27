/* US-only (SLUS_200.79 0x260e80): the Japanese build has no proportional ASCII glyphs. */
#include "044_kanji.h"

#if DW2_REGION >= DW2_REGION_US
/* 12-byte ASCII cell table (KMakeSp): u, v and the glyph width, indexed by c - 32. */
typedef struct { int u, v, w; } AsciiCell;
extern AsciiCell gAsciiCell[];
/* Pen advance of one ASCII glyph: its width scaled to the window glyph width (22 = full cell), plus 2. */
#if DW2_REGION >= DW2_REGION_EU
/* Europe: 8-bit codes; 32..125 and the accented letters 177..196 (cells 94..113). */
static __inline__ int AsciiValid(unsigned char c)
{
    if ((c >= 32 && c <= 125) || (c >= 177 && c <= 196))
        return 1;
    return 0;
}

int mojidumewx(int c)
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
int mojidumewx(int c)
{
    unsigned char i = c - 32;

    return i < 96 ? gAsciiCell[i].w * (int)kc.moji_w / 22 + 2 : 0;
}
#endif
#endif
