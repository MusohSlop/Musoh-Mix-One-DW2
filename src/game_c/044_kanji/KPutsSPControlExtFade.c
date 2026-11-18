#include "044_kanji.h"
#include "069_setprim.h"

enum {
    GLYPH_FADE_IN = 11,
    GLYPH_FADE_OUT = 12,
    GS_GLYPH_PRIM = 0x31c,
    GS_PRIM_ALPHA_BLEND = 1 << 6,
    GS_ALPHA_OPAQUE = 128,
    GS_ALPHA_SHIFT = 24
};

#define RGBAQ_KEEP_BITS (~(0xffULL << GS_ALPHA_SHIFT))

typedef struct {
    u64 texture, primitive;
    GsprmGourTexVtx vertex[4];
} GlyphSprite;

typedef struct {
    unsigned char header[0x20];
    GlyphSprite sprite;
} GlyphPacket;

static __inline__ int alpha_bits(int alpha)
{
    return (int)((unsigned int)alpha << GS_ALPHA_SHIFT);
}

void KPutsSPControlExtFade(int id)
{
    SpAnim *p = &kc.sp_anim[id][1];
    GlyphSprite *sprite;
    int from, to, a, done;
    unsigned int half;

    if (kc.sp_enabled && p->active) {
        sprite = &((GlyphPacket *)KspbufSelect(1, id))->sprite;
        if (p->counter <= p->time) {
            sprite->primitive = GS_GLYPH_PRIM | GS_PRIM_ALPHA_BLEND;
            if (p->mode == GLYPH_FADE_OUT) {
                from = GS_ALPHA_OPAQUE;
                to = 0;
            } else {
                from = 0;
                to = GS_ALPHA_OPAQUE;
            }
            half = p->time / 2;
            if (p->counter < half) {
                done = p->counter;
                a = Kajyuu(from, half - done, to, p->counter);
                sprite->vertex[0].rgbaq = (sprite->vertex[0].rgbaq & RGBAQ_KEEP_BITS) | alpha_bits(a);
                sprite->vertex[1].rgbaq = (sprite->vertex[1].rgbaq & RGBAQ_KEEP_BITS) | alpha_bits(a);
                sprite->vertex[2].rgbaq = (sprite->vertex[2].rgbaq & RGBAQ_KEEP_BITS) | alpha_bits(from);
                sprite->vertex[3].rgbaq = (sprite->vertex[3].rgbaq & RGBAQ_KEEP_BITS) | alpha_bits(from);
            } else {
                done = p->counter - half;
                a = Kajyuu(from, half - done, to, done);
                sprite->vertex[0].rgbaq = (sprite->vertex[0].rgbaq & RGBAQ_KEEP_BITS) | alpha_bits(to);
                sprite->vertex[1].rgbaq = (sprite->vertex[1].rgbaq & RGBAQ_KEEP_BITS) | alpha_bits(to);
                sprite->vertex[2].rgbaq = (sprite->vertex[2].rgbaq & RGBAQ_KEEP_BITS) | alpha_bits(a);
                sprite->vertex[3].rgbaq = (sprite->vertex[3].rgbaq & RGBAQ_KEEP_BITS) | alpha_bits(a);
            }
            p->counter++;
        } else {
            if (p->mode == GLYPH_FADE_IN)
                sprite->primitive = GS_GLYPH_PRIM;
            p->active = 0;
        }
    }
}
