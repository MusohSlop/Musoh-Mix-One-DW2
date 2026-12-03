#include "044_kanji.h"
#include "069_setprim.h"
#include "194_graphdev.h"
/* GS XYZ2 as the sibling KPutsSeatSub writes it: plain 16-bit x and y, 32-bit z. */
typedef struct { unsigned short x, y; unsigned int z; } GlyphXYZ;
typedef struct { u64 rgbaq; GsprmUV uv; GlyphXYZ xyz; } GlyphVertex;
typedef struct { u64 tex0, prim; GlyphVertex vertex[4]; } GlyphSprite;
typedef struct { unsigned int vif[4]; u64 tag[2]; GlyphSprite sprite; } GlyphPacket;
typedef struct { u64 address; int width, height, format; int reserved[3]; } TextureBuffer;
enum { GLYPH_COLUMNS = 42, GLYPH_SIZE = 24 };
#define TEX0(tbp,tbw,psm,tw,th,tcc,tfx,cbp,cpsm,csm,csa,cld) ((u64)(tbp)|((u64)(tbw)<<14)|((u64)(psm)<<20)|((u64)(tw)<<26)|((u64)(th)<<30)|((u64)(tcc)<<34)|((u64)(tfx)<<35)|((u64)(cbp)<<37)|((u64)(cpsm)<<51)|((u64)(csm)<<55)|((u64)(csa)<<56)|((u64)(cld)<<61))
#define gTex ((TextureBuffer *)gulTexData)
#define gClut ((TextureBuffer *)gulClutData)


#if DW2_REGION >= DW2_REGION_US
/* US: one ASCII glyph from the 12-byte cell table (u, v of the 24 x 32 cell), indexed by c - 32. */
typedef struct { int u, v, w; } AsciiCell;
extern AsciiCell gAsciiCell[];

void KMakeSp(unsigned int handle, int mode, int c)
{
    unsigned int index;
    GlyphPacket *packet;
    GlyphSprite *sprite;
    int x, y, w, h;
    int i;

    index = kc.sp_enabled;
    if (index >= KC_SPRITES || !kc.sprite[index].used)
        return;
    kc.entry[handle].end = index;
    packet = (GlyphPacket *)KspbufSelect(1, kc.sp_enabled);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: no VIF quadword or GIF tag (KPutsVifTrans's recorder reads the glyph's words after them) */
#else
    packet->tag[0] = VGT_TAG[0];
    packet->vif[0] = 0x11000000;
    packet->vif[3] = 0x50000008;
    packet->vif[1] = 0;
    packet->vif[2] = 0;
    packet->tag[1] = VGT_TAG[1];
#endif
    sprite = &packet->sprite;
    {
#if DW2_REGION >= DW2_REGION_EU
        u64 t = TEX0(gTex[2].address >> 6, 8, 0x14, 9, 8, 1, 0, 0, 2, 0, 0, 4);  /* 512-wide glyph sheet */
#else
        u64 t = TEX0(gTex[2].address >> 6, 16, 0x14, 10, 8, 1, 0, 0, 2, 0, 0, 4);
#endif

        t = (t & 0xfff8001fffffffffULL) | ((gClut[280 + kc.main_color].address >> 6) << 37);
        sprite->tex0 = t;
        sprite->prim = 0x31c;
    }
    KPutsSetRGBAll(sprite, kc.frame_color);

#if DW2_REGION >= DW2_REGION_EU
    /* Europe: 8-bit codes; the accented letters 177..196 use cells 94..113 (as in mojidumewx). */
    {
        unsigned char ch = c;
        unsigned char k = ch - 32;

        i = k <= 93 ? ch - 32 : ch - 83;
    }
#else
    i = c - 32;
#endif
    x = gScreenX + kc.offset_x + kc.cursor_x;
    y = gScreenY + kc.offset_y / gResV_div + kc.cursor_y;
    w = kc.moji_w;
    h = (int)kc.glyph_h / gResV_div;
    {
        unsigned int x0 = x << 4, y0 = y << 4;
        unsigned int x1 = (x + w) << 4, y1 = (y + h) << 4;

        sprite->vertex[0].xyz.z = 0xffff;
        sprite->vertex[1].xyz.z = 0xffff;
        sprite->vertex[2].xyz.z = 0xffff;
        sprite->vertex[3].xyz.z = 0xffff;
        sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = x0;
        sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = y0;
        sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = x1;
        sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = y1;
    }
    x = gAsciiCell[i].u;
    y = gAsciiCell[i].v;
    x += 1;
    y += 1;
    {
        unsigned int u0 = x << 4, v0 = y << 4;
        unsigned int u1 = (x + 22) << 4, v1 = (y + 30) << 4;

#if DW2_REGION >= DW2_REGION_EU
        sprite->vertex[0].uv.u = u0;
        sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0;
        sprite->vertex[2].uv.u = u0;
        sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1;
        sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1;
#else
        sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0;
        sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1;
        sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0;
        sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1;
#endif
    }

    if (mode)
        KPutsSpAnimeSet(kc.sp_enabled, 1, mode, 0, 0, 0, 0, 0, 0);
    kc.sp_enabled++;
}
#else
void KMakeSp(unsigned int handle, int mode, int force)
{
    unsigned int index;
    GlyphPacket *packet;
    GlyphSprite *sprite;
    int x, y, w, h;
    int i;
    unsigned int id;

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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC: no VIF quadword or GIF tag (KPutsVifTrans's recorder reads the glyph's words after them) */
#else
    packet->tag[0] = VGT_TAG[0];
    packet->vif[0] = 0x11000000;
    packet->vif[3] = 0x50000008;
    packet->vif[1] = 0;
    packet->vif[2] = 0;
    packet->tag[1] = VGT_TAG[1];
#endif
    sprite = &packet->sprite;
    {
        u64 t = TEX0(gTex[2].address >> 6, 16, 0x14, 10, 10, 1, 0, 0, 2, 0, 0, 4);

        t = (t & 0xfff8001fffffffffULL) | ((gClut[280 + kc.main_color].address >> 6) << 37);
        sprite->tex0 = t;
        sprite->prim = 0x31c;
    }
    KPutsSetRGBAll(sprite, kc.frame_color);

    /* Screen rectangle of the run from (last_x, last_y) to (offset_x, offset_y). */
    x = gScreenX + kc.x + kc.last_x * kc.moji_w + kc.cursor_x;
    y = gScreenY + kc.y + kc.last_y * kc.moji_h / gResV_div + kc.cursor_y;
    w = (kc.offset_x - kc.last_x) * kc.moji_w;
    h = (kc.offset_y - kc.last_y + 1) * (kc.moji_w / gResV_div);
    {
        unsigned int x0 = x << 4, y0 = y << 4;
        unsigned int x1 = (x + w) << 4, y1 = (y + h) << 4;

        sprite->vertex[0].xyz.z = 0xffff;
        sprite->vertex[1].xyz.z = 0xffff;
        sprite->vertex[2].xyz.z = 0xffff;
        sprite->vertex[3].xyz.z = 0xffff;
        id = kc.sp_enabled;
        sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = x0;
        sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = y0;
        sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = x1;
        sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = y1;
    }

    /* Texture rectangle: the glyph cells first..last on the 42-column sheet, inset by one texel. */
    {
        int size = GLYPH_SIZE;
        int fr, fc, lr, lc;

        fr = kc.sprite[id].first / GLYPH_COLUMNS;
        fc = kc.sprite[id].first % GLYPH_COLUMNS;
        lr = kc.sprite[id].last / GLYPH_COLUMNS;
        lc = kc.sprite[id].last % GLYPH_COLUMNS;
        x = fc * size + 1;
        y = fr * size;
        w = (lc - fc + 1) * size - 2;
        h = (lr - fr + 1) * size - 2;
        y += 1;
        {
            unsigned int u0 = x << 4, v0 = y << 4;
            unsigned int u1 = (x + w) << 4, v1 = (y + h) << 4;

            sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = u0;
            sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1;
            sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0;
            sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1;
        }
    }

    if (mode)
        KPutsSpAnimeSet(id, 1, mode, 0, 0, 0, 0, 0, 0);
    kc.sp_enabled++;
    kc.last_x = kc.offset_x;
    kc.last_y = kc.offset_y;
}
#endif
