#include "044_kanji.h"
#include "069_setprim.h"
#include "194_graphdev.h"
typedef struct { unsigned int x:16, y:16; unsigned int z:32; } BXYZ;
typedef struct { u64 rgbaq; GsprmUV uv; BXYZ xyz; } BVtx;
typedef struct { u64 tex0, prim; BVtx vertex[4]; } GlyphSprite;
typedef struct { unsigned int vif[4]; u64 tag[2]; GlyphSprite sprite; } GlyphPacket;
typedef struct { u64 address; int width, height, format; int reserved[3]; } TextureBuffer;
enum { GLYPH_COLUMNS = 42, GLYPH_SIZE = 24 };
#define TEX0(tbp,tbw,psm,tw,th,tcc,tfx,cbp,cpsm,csm,csa,cld) ((u64)(tbp)|((u64)(tbw)<<14)|((u64)(psm)<<20)|((u64)(tw)<<26)|((u64)(th)<<30)|((u64)(tcc)<<34)|((u64)(tfx)<<35)|((u64)(cbp)<<37)|((u64)(cpsm)<<51)|((u64)(csm)<<55)|((u64)(csa)<<56)|((u64)(cld)<<61))
#define gTex ((TextureBuffer *)gulTexData)
#define gClut ((TextureBuffer *)gulClutData)


void KMakeSp(unsigned int handle, int mode, int force)
{
    unsigned int index;
    GlyphPacket *packet;
    GlyphSprite *sprite;
    int left, top, right, bottom;
    unsigned int id;
    int first, last; int u0, v0, u1, v1;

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
    packet->tag[0] = VGT_TAG[0]; packet->vif[0] = 0x11000000; packet->vif[3] = 0x50000008; packet->vif[1] = 0; packet->vif[2] = 0; packet->tag[1] = VGT_TAG[1]; sprite = &packet->sprite;
    { u64 t = TEX0(gTex[2].address >> 6, 16, 0x14, 10, 10, 1, 0, 0, 2, 0, 0, 4); t = (t & 0xfff8001fffffffffULL) | ((gClut[280 + kc.main_color].address >> 6) << 37); sprite->tex0 = t; sprite->prim = 0x31c; }
    KPutsSetRGBAll(sprite, kc.frame_color);
    { int w; int q; register int ly asm("$17"); register int xa asm("$4");
    ly = kc.last_y;
    xa = gScreenX + ({ int t_ = ({ int t_ = ({ register int t_ asm("$2") = kc.x; __asm__("" : "+r"(t_));  t_; }); __asm__("" : "+r"(t_));  t_; }); __asm__("" : "+r"(t_));  t_; }); __asm__("" : "+r"(xa)); /* FAKEMATCH */
    left = xa + kc.last_x * kc.moji_w + ({ int t_ = ({ register int t_ asm("$6") = kc.cursor_x; __asm__("" : "+r"(t_));  t_; }); __asm__("" : "+r"(t_));  t_; }); /* FAKEMATCH */
    top = gScreenY + ({ int t_ = kc.y; __asm__("" : "+r"(t_));  t_; }) + ly * kc.moji_h / gResV_div + ({ register int t_ asm("$15") = kc.cursor_y; __asm__("" : "+r"(t_)); t_; }); /* FAKEMATCH */
    q = kc.moji_w / gResV_div;
    __asm__("" : "+r"(ly)); /* FAKEMATCH */
    bottom = ({ register int t_ asm("$3") = (kc.offset_y - ly + 1); __asm__("" : "+r"(t_)); t_; }) * q + top; /* FAKEMATCH */
    right = ({ register int t_ asm("$24") = (kc.offset_x - kc.last_x); __asm__("" : "+r"(t_)); t_; }) * kc.moji_w + left; /* FAKEMATCH */
        sprite->vertex[0].xyz.z = 0xffff;
    sprite->vertex[1].xyz.z = 0xffff;
    sprite->vertex[2].xyz.z = 0xffff;
    id = kc.sp_enabled;
    __asm__("" : "+r"(top)); /* FAKEMATCH */
    sprite->vertex[3].xyz.z = 0xffff;
    { int dmy = 1 / (bottom); } /* FAKEMATCH */
    { int size = GLYPH_SIZE; int fr, fc, lr, lc;
    sprite->vertex[3].xyz.x = sprite->vertex[1].xyz.x = right << 4;
    sprite->vertex[3].xyz.y = sprite->vertex[2].xyz.y = bottom << 4;
    sprite->vertex[1].xyz.y = sprite->vertex[0].xyz.y = top << 4;
    __asm__("" : "+r"(q)); /* FAKEMATCH */
    first = kc.sprite[id].first; last = kc.sprite[id].last;
    { int dmy = 1 / (q); } /* FAKEMATCH */
    sprite->vertex[2].xyz.x = sprite->vertex[0].xyz.x = left << 4;
  fr = first / GLYPH_COLUMNS; fc = first % GLYPH_COLUMNS; lr = last / GLYPH_COLUMNS; lc = last % GLYPH_COLUMNS;
    v0 = fr * size + 1;
    __asm__("" : "+r"(top)); /* FAKEMATCH */
    __asm__("" : "+r"(right)); /* FAKEMATCH */
    sprite->vertex[1].uv.v = sprite->vertex[0].uv.v = v0 << 4;
    u0 = fc * size + 1;
    u1 = (lc - fc + 1) * size - 2; u1 += u0;
    { register unsigned short h_ asm("$17") = u0 << 4; /* FAKEMATCH */ sprite->vertex[2].uv.u = sprite->vertex[0].uv.u = h_; }
    sprite->vertex[3].uv.u = sprite->vertex[1].uv.u = u1 << 4;
    v1 = (lr - fr + 1) * size - 2; v1 += v0;
    __asm__("" : "+r"(ly)); /* FAKEMATCH */
    }
    }
    __asm__("" : "+r"(right)); /* FAKEMATCH */
    __asm__("" : "+r"(top)); /* FAKEMATCH */
    sprite->vertex[3].uv.v = sprite->vertex[2].uv.v = v1 << 4;
    if (mode)
        KPutsSpAnimeSet(id, 1, mode, 0, 0, 0, 0, 0, 0);
    kc.sp_enabled++;
    kc.last_x = kc.offset_x;
    kc.last_y = kc.offset_y;
}
