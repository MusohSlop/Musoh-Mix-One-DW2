/* US-only (SLUS_200.79 0x25cbf8): the Japanese build has no word wrap. */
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

    if (i < 96) {
        int m = kc.moji_w;

        return gAsciiCell[i].w * m / 22 + 2;
    }
    return 0;
}
#endif

/* Word wrap (tango tani kaigyou: line break by word): nonzero when the word at text, drawn from
   pen x, would pass the right edge limit. A leading space counts one space; a leading newline wraps. */
int tango_tani_kaigyou(unsigned int x, unsigned int limit, char *text)
{
    int len;
    char *s;

    len = 0;
    s = text;
    if (*text != 0 && *text != '\n' && *text != ' ') for (;;) {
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
        if (*s == 0 || *s == '\n' || *s == ' ')
            break;
    }
#if DW2_REGION >= DW2_REGION_EU
    if (s == text && *s == ' ')
        len = GlyphAdvance(' ');
    if (s == text && *s == '\n')
        return 1;
    return limit < x + len;
#else
    if (s == text) {
        if (*s == ' ')
            len = GlyphAdvance(' ');
        if (*s == '\n')
            return 1;
    }
    __asm__("" : : "r"(text), "r"(s)); /* FAKEMATCH: keeps text in a register (s2) */
    return limit < x + len;
#endif
}
#endif
