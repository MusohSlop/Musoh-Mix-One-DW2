#include "194_graphdev.h"
#include "region.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_render.h"     /* PC: the renderer's image and sync calls */
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_texload.h"
#endif

typedef struct {
    u_long address;
    int width;
    int height;
    int format;
    int pad[3];
} TexBuffData;

typedef struct {
    sceGifTag setup;
    u_long bitbltbuf, bitbltbuf_addr;
    u_long trxpos, trxpos_addr;
    u_long trxreg, trxreg_addr;
    u_long trxdir, trxdir_addr;
    sceGifTag image;
} __attribute__((aligned(16))) sceGsLoadImage;

enum { KANJI_GLYPH_COUNT = 1252, KANJI_CELL_SIZE = 24 };

typedef struct {
    u_long128 pixels[KANJI_CELL_SIZE * KANJI_CELL_SIZE / 2 / sizeof(u_long128)];
} KanjiGlyph;

extern void FlushCache(int);
extern int sceGsSetDefLoadImage(sceGsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(sceGsLoadImage *, u_long128 *);
extern int sceGsSyncPath(int, unsigned short);
extern KanjiGlyph *KanjiFont;
extern TexBuffData *gulTexData;
extern unsigned int knjfont[KANJI_GLYPH_COUNT];

static __inline__ unsigned int FindGlyph(unsigned int code)
{
    unsigned int low, high, mid;

    /* The endpoint guard keeps the search inside the sorted code table. */
    if (code < knjfont[0])
        return 0;
    if (code > knjfont[KANJI_GLYPH_COUNT - 1])
        return 0;
    low = 0;
    high = KANJI_GLYPH_COUNT;
    while (1) {
        if (high < low) {
            mid = 0;
            break;
        }
        mid = (low + high) >> 1;
        if (code == knjfont[mid])
            break;
        if (knjfont[mid] < code)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return mid;
}

#if DW2_REGION >= DW2_REGION_US
/* US: no kanji font; the text is only walked to its end. */
void KanjiLoadUV(char *text, int x, int y)
{
    while (*text)
        text++;
}
#else
void KanjiLoadUV(char *text, int x, int y)
{
    sceGsLoadImage image;

    while (*text) {
        unsigned char first = text[0], second = text[1];
        if ((unsigned char)(first + 0x80) < 0x20 || (unsigned char)(first + 0x20) < 0x1d) {
            KanjiGlyph *glyph = &KanjiFont[FindGlyph((first << 8) | second)];
            text++;
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
            FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            r_image_load_init(&image, (short)(gulTexData[2].address >> 6), 16, 20, x, y,
                                KANJI_CELL_SIZE, KANJI_CELL_SIZE);
#else
            sceGsSetDefLoadImage(&image, (short)(gulTexData[2].address >> 6), 16, 20, x, y,
                                KANJI_CELL_SIZE, KANJI_CELL_SIZE);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            DW2_TEXTURE_LOAD((short)(gulTexData[2].address >> 6), 16, 20, x, y, KANJI_CELL_SIZE, KANJI_CELL_SIZE,
                             glyph->pixels);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
            FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            r_image_load(&image, glyph->pixels);
#else
            sceGsExecLoadImage(&image, glyph->pixels);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            r_sync(0);
#else
            sceGsSyncPath(0, 0);
#endif
            x += KANJI_CELL_SIZE;
        }
        text++;
    }
}
#endif
