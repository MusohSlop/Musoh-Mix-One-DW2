/* US-only (SLUS_200.79 0x260e80): the Japanese build has no proportional ASCII glyphs. */
#include "044_kanji.h"

#if DW2_REGION >= DW2_REGION_US
/* 12-byte ASCII cell table (KMakeSp): u, v and the glyph width, indexed by c - 32. */
typedef struct { int u, v, w; } AsciiCell;
extern AsciiCell gAsciiCell[];
/* Pen advance of one ASCII glyph: its width scaled to the window glyph width (22 = full cell), plus 2. */
int mojidumewx(int c)
{
    unsigned char i = c - 32;

    return i < 96 ? gAsciiCell[i].w * (int)kc.moji_w / 22 + 2 : 0;
}
#endif
