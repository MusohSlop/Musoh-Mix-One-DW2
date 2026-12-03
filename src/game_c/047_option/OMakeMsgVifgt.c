#include "044_kanji.h"
#include "069_setprim.h"

/* FAKEMATCH: file-local vertex type with x/y bit-fields (the GS XYZ layout) in place of
   GsprmGourTexVtx: the halfword stores then share the unsigned int alias set, so the
   step/u/v loads wait for them as in the original. */
typedef struct GlyphVertex {
    u64 rgbaq;
    GsprmUV uv;
    struct {
        unsigned int x : 16, y : 16;
        unsigned int z;
    } xyz;
} GlyphVertex;

typedef struct GlyphSprite {
    u64 texture, primitive;
    GlyphVertex vertex[4];
} GlyphSprite;

typedef struct GlyphPacket {
    unsigned int vif[4];
    u64 tag[2];
    GlyphSprite sprite;
} GlyphPacket;

typedef struct OptionFont {
    int u, v;
    unsigned int columns;
} OptionFont;

extern unsigned char mojimember[3][48];
extern unsigned int mojinummax[3], OFontUVSize[3];
extern OptionFont mojitb[3];
extern u64 OTexGet(int id, int font);

enum {
    GlyphCellCount = sizeof(mojimember[0]),
    VifFlush = 0x11000000,
    VifDirect = 0x50000000,
    GlyphGifQwords = (sizeof(((GlyphPacket *)0)->tag) + sizeof(GlyphSprite)) / 16,
    GsTriangleStrip = 4,
    GsGouraud = 1 << 3,
    GsTextured = 1 << 4,
    GsFixedUv = 1 << 8,
    GsContext2 = 1 << 9
};

static inline unsigned int FindGlyph(unsigned char character, int font)
{
    unsigned int i, none, glyph, limit = mojinummax[font];
    unsigned char *chars = mojimember[font];

    i = 0;
    if (limit != 0) {
    search:
        if (character == *chars)
            goto found;
        chars++;
        if (++i < limit)
            goto search;
    }
found:
    none = GlyphCellCount;
    glyph = i;
    if (i >= limit)
        glyph = none;
    return glyph;
}

int OMakeMsgVifgt(int character, GlyphPacket *packet, unsigned int size,
                 int font, int x, int y)
{
    unsigned int glyph;
    GlyphSprite *sprite;

    /* FAKEMATCH: dead store; an early mention keeps glyph canonical over the search result in cse */
    glyph = 0;
    glyph = FindGlyph(character, font);
    if (glyph == GlyphCellCount)
        return 0;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: no VIF quadword or GIF tag (the glyph's recorder reads the sprite's words) */
#else
    packet->tag[0] = VGT_TAG[0];
    packet->vif[0] = VifFlush;
    packet->vif[3] = VifDirect | GlyphGifQwords;
    packet->vif[1] = 0;
    packet->vif[2] = 0;
    packet->tag[1] = VGT_TAG[1];
#endif
    sprite = &packet->sprite;

    sprite->texture = OTexGet(97, font);
    sprite->primitive = GsTriangleStrip | GsGouraud | GsTextured | GsFixedUv | GsContext2;
    KPutsSetRGBAll(sprite, 15);
    __asm__("" :: "r"(x)); /* FAKEMATCH: zero-byte reference to x */
    {
        int left = gScreenX + x;
        int top = gScreenY + y / gResV_div;
        unsigned int height;
        unsigned int columns, step, u, v;
        int width;

        height = size / gResV_div;
        /* FAKEMATCH: zero-byte reference to glyph; with it glyph outranks x in global allocation (s3, x s4) */
        __asm__("" :: "r"(glyph));
        sprite->vertex[0].xyz.z = 65535;
        sprite->vertex[1].xyz.z = 65535;
        sprite->vertex[2].xyz.z = 65535;
        sprite->vertex[3].xyz.z = 65535;
        columns = mojitb[font].columns;
        /* FAKEMATCH: x stores through unsigned short views (not the bit-field) leave the step load's
           alias set, so the x chains drop below the OFontUVSize address in sched1 priority. */
        *(unsigned short *)&sprite->vertex[2].xyz = *(unsigned short *)&sprite->vertex[0].xyz = left << 4;
        {
            /* FAKEMATCH: the right edge held in v0, so the return value's li v0,1 waits for
               these stores in sched1 as in the original. */
            register unsigned short right asm("$2") = (left + size) << 4;

            sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = right;
        }
        sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = top << 4;
        sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = (top + height) << 4;
        __asm__("" :: "r"(&OFontUVSize[font])); /* FAKEMATCH */
        step = OFontUVSize[font];
        u = mojitb[font].u + (glyph % columns) * step;
        v = mojitb[font].v + (glyph / columns) * step;
        width = step - 2;
        x = u + 1;
        y = v + 1;
        sprite->vertex[0].uv.u = x << 4;
        sprite->vertex[0].uv.v = y << 4;
        sprite->vertex[1].uv.u = (x + width) << 4;
        sprite->vertex[2].uv.v = (y + width) << 4;
        sprite->vertex[1].uv.v = y << 4;
        sprite->vertex[2].uv.u = x << 4;
        sprite->vertex[3].uv.u = (x + width) << 4;
        sprite->vertex[3].uv.v = (y + width) << 4;
    }
    return 1;
}
