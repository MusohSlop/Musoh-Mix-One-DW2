#include "044_kanji.h"
#include "069_setprim.h"
#include "194_graphdev.h"

/* VGT_TAG sends TEX0_2, PRIM and four RGBAQ/UV/XYZ2 vertices. */
typedef struct {
    u64 tex0, prim;
    GsprmGourTexVtx vertex[4];
} GlyphSprite;

typedef struct {
    unsigned int vif[4];
    u64 tag[2]; /* u64, not sceGifTag (u_long): the VGT_TAG[1] load must stay below the tag[0] store */
    GlyphSprite sprite;
} GlyphPacket;

typedef struct {
    u64 address;
    int width, height, format;
    int reserved[3];
} TextureBuffer;

enum { GLYPH_BUFFER = 2, GLYPH_PALETTE = 280, GLYPH_COLUMNS = 42, GLYPH_SIZE = 24 };

void KMakeSp(unsigned int handle, int mode, int force)
{
    unsigned int index, id;
    GlyphPacket *packet;
    GlyphSprite *sprite;
    int left, top, right, bottom;
    int first, last, first_col, first_row, column_span, row_span;
    int u0, v0, u1, v1;
    u64 texture, palette;
    int last_x, last_y;
    unsigned int moji_w;

    if (!force && kc.put_type == 1)
        return;
    index = kc.sp_enabled;
    if (index >= 256 || !kc.sprite[index].used) {
        kc.last_x = kc.offset_x;
        kc.last_y = kc.offset_y;
        return;
    }

    kc.entry[handle].end = index;
    packet = (GlyphPacket *)KspbufSelect(1, kc.sp_enabled);
    packet->vif[1] = 0;
    packet->tag[0] = VGT_TAG[0];
    packet->tag[1] = VGT_TAG[1];
    packet->vif[0] = 0x11000000;
    packet->vif[3] = 0x50000008;
    sprite = &packet->sprite;
    packet->vif[2] = 0;

    /* The atlas uses PSMT4 and a PSMCT16 palette. */
    palette = gulClutData[GLYPH_PALETTE + kc.main_color][0] >> 6;
    texture = ((TextureBuffer *)gulTexData)[GLYPH_BUFFER].address >> 6;
    texture = (texture | 0x80100006a9440000ULL) & 0xfff8001fffffffffULL;
    sprite->tex0 = texture | (palette << 37);
    sprite->prim = 0x31c;
    KPutsSetRGBAll(sprite, kc.frame_color);

    last_x = kc.last_x;
    moji_w = kc.moji_w;
    left = gScreenX + kc.x + last_x * moji_w + kc.cursor_x;
    last_y = kc.last_y;
    top = gScreenY + kc.y + (last_y * kc.moji_h) / (unsigned int)gResV_div + kc.cursor_y;
    sprite->vertex[0].xyz.y = (unsigned int)top << 4;
    sprite->vertex[0].xyz.z = 0xffff;
    right = left + (kc.offset_x - last_x) * moji_w;
    bottom = top + (kc.offset_y - last_y + 1) * (moji_w / (unsigned int)gResV_div);
    sprite->vertex[1].xyz.y = (unsigned int)top << 4;
    sprite->vertex[2].xyz.x = (unsigned int)left << 4;
    sprite->vertex[0].xyz.x = (unsigned int)left << 4;
    sprite->vertex[1].xyz.z = 0xffff;
    sprite->vertex[2].xyz.z = 0xffff;
    sprite->vertex[1].xyz.x = (unsigned int)right << 4;
    sprite->vertex[2].xyz.y = (unsigned int)bottom << 4;
    sprite->vertex[3].xyz.z = 0xffff;
    id = kc.sp_enabled;
    sprite->vertex[3].xyz.x = (unsigned int)right << 4;
    sprite->vertex[3].xyz.y = (unsigned int)bottom << 4;

    first = kc.sprite[id].first;
    last = kc.sprite[id].last;
    first_col = first % GLYPH_COLUMNS;
    column_span = last % GLYPH_COLUMNS - first_col;
    first_row = first / GLYPH_COLUMNS;
    v0 = first_row * GLYPH_SIZE + 1;
    u0 = first_col * GLYPH_SIZE + 1;
    sprite->vertex[0].uv.v = (unsigned int)v0 << 4;
    u1 = u0 + (column_span * GLYPH_SIZE + GLYPH_SIZE - 2);
    row_span = last / GLYPH_COLUMNS - first_row;
    v1 = v0 + (row_span * GLYPH_SIZE + GLYPH_SIZE - 2);
    sprite->vertex[3].uv.u = (unsigned int)u1 << 4;
    sprite->vertex[0].uv.u = (unsigned int)u0 << 4;
    sprite->vertex[1].uv.u = (unsigned int)u1 << 4;
    sprite->vertex[3].uv.v = (unsigned int)v1 << 4;
    sprite->vertex[2].uv.v = (unsigned int)v1 << 4;
    sprite->vertex[2].uv.u = (unsigned int)u0 << 4;
    sprite->vertex[1].uv.v = (unsigned int)v0 << 4;

    if (mode)
        KPutsSpAnimeSet(id, 1, mode, 0, 0, 0, 0, 0, 0);
    kc.sp_enabled++;
    kc.last_x = kc.offset_x;
    kc.last_y = kc.offset_y;
}
