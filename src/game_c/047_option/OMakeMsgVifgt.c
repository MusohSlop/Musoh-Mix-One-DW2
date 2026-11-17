#include "044_kanji.h"
#include "069_setprim.h"

typedef struct GlyphSprite {
    u64 texture, primitive;
    GsprmGourTexVtx vertex[4];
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

static inline unsigned int FindGlyph(unsigned char character, int font)
{
    unsigned int i, limit = mojinummax[font];
    unsigned char *chars = mojimember[font];

    for (i = 0; i < limit; i++, chars++)
        if (character == *chars)
            break;
    return i < limit ? i : 48;
}

int OMakeMsgVifgt(int character, GlyphPacket *packet, unsigned int size,
                 int font, int x, int y)
{
    unsigned int glyph = FindGlyph(character, font);
    GlyphSprite *sprite;

    if (glyph == 48)
        return 0;
    packet->tag[0] = VGT_TAG[0];
    packet->vif[1] = 0;
    packet->vif[2] = 0;
    packet->vif[0] = 0x11000000;
    packet->vif[3] = 0x50000008;
    packet->tag[1] = VGT_TAG[1];
    sprite = &packet->sprite;

    sprite->texture = OTexGet(97, font);
    sprite->primitive = 0x31c;
    KPutsSetRGBAll(sprite, 15);
    {
        int left = gScreenX + x;
        int top = gScreenY + y / gResV_div;
        unsigned int height = size / gResV_div;

        sprite->vertex[3].xyz.z = 65535;
        sprite->vertex[0].xyz.z = 65535;
        sprite->vertex[1].xyz.z = 65535;
        sprite->vertex[2].xyz.z = 65535;
        sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = left << 4;
        sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = (left + size) << 4;
        sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = top << 4;
        sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = (top + height) << 4;
    }
    {
        OptionFont *layout = &mojitb[font];
        unsigned int step = OFontUVSize[font];
        int width = step - 2;
        unsigned int u = layout->u + (glyph % layout->columns) * step;
        unsigned int v = layout->v + (glyph / layout->columns) * step;

        y = v + 1;
        x = u + 1;
        sprite->vertex[3].uv.v = (y + width) << 4;
        sprite->vertex[1].uv.v = y << 4;
        sprite->vertex[2].uv.u = x << 4;
        sprite->vertex[3].uv.u = (x + width) << 4;
        sprite->vertex[0].uv.u = x << 4;
        sprite->vertex[0].uv.v = y << 4;
        sprite->vertex[1].uv.u = (x + width) << 4;
        sprite->vertex[2].uv.v = (y + width) << 4;
    }
    return 1;
}
