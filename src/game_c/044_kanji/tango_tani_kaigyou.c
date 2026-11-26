/* US-only (SLUS_200.79 0x25cbf8): the Japanese build has no word wrap. */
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

    if (i < 96) {
        int m = kc.moji_w;

        return gAsciiCell[i].w * m / 22 + 2;
    }
    return 0;
}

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
    if (s == text) {
        if (*s == ' ')
            len = GlyphAdvance(' ');
        if (*s == '\n')
            return 1;
    }
    __asm__("" : : "r"(text), "r"(s)); /* FAKEMATCH: keeps text in a register (s2) */
    return limit < x + len;
}
#endif
