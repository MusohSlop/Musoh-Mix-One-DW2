#include "044_kanji.h"
#include "069_setprim.h"

enum {
    GLYPH_TOP_LEFT,
    GLYPH_TOP_RIGHT,
    GLYPH_BOTTOM_LEFT,
    GLYPH_BOTTOM_RIGHT
};

enum {
    GS_GLYPH_PRIM = 0x31c,
    GS_PRIM_ALPHA_BLEND = 1 << 6,
    GS_ALPHA_OPAQUE = 128,
    GS_ALPHA_SHIFT = 24
};

#define RGBAQ_ALPHA_MASK (0xffULL << GS_ALPHA_SHIFT)

/* The mode-14 setup stores the source and destination U and X values here. */
typedef struct {
    int active, mode;
    int from_u, to_u, from_x, to_x;
    int reserved[2];
    int duration, elapsed;
} LeftFadeAnimation;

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

void KPutsSPControlLeftFade(int id)
{
    LeftFadeAnimation *fade = (LeftFadeAnimation *)&kc.sp_anim[id][1];
    GlyphSprite *sprite;
    int time, counter, left_alpha, right_alpha, edge_end, edge_remaining;

    if (kc.sp_enabled && fade->active) {
        sprite = &((GlyphPacket *)KspbufSelect(1, id))->sprite;
        if (fade->elapsed <= fade->duration) {
            int midpoint, right_elapsed, right_duration;

            sprite->primitive = GS_GLYPH_PRIM | GS_PRIM_ALPHA_BLEND;
            time = fade->duration;
            counter = fade->elapsed;
            midpoint = time / 2;
            right_elapsed = counter > midpoint ? counter - midpoint : 0;
            right_duration = time - midpoint;
            left_alpha = Kajyuu(0, time - counter, GS_ALPHA_OPAQUE, counter);
            right_alpha = Kajyuu(0, right_duration - right_elapsed, GS_ALPHA_OPAQUE, right_elapsed);
            sprite->vertex[GLYPH_TOP_LEFT].rgbaq =
                (sprite->vertex[GLYPH_TOP_LEFT].rgbaq & ~RGBAQ_ALPHA_MASK) | alpha_bits(left_alpha);
            sprite->vertex[GLYPH_TOP_RIGHT].rgbaq =
                (sprite->vertex[GLYPH_TOP_RIGHT].rgbaq & ~RGBAQ_ALPHA_MASK) | alpha_bits(right_alpha);
            sprite->vertex[GLYPH_BOTTOM_LEFT].rgbaq =
                (sprite->vertex[GLYPH_BOTTOM_LEFT].rgbaq & ~RGBAQ_ALPHA_MASK) | alpha_bits(left_alpha);
            sprite->vertex[GLYPH_BOTTOM_RIGHT].rgbaq =
                (sprite->vertex[GLYPH_BOTTOM_RIGHT].rgbaq & ~RGBAQ_ALPHA_MASK) | alpha_bits(right_alpha);
            edge_end = fade->duration / 2;
            counter = fade->elapsed;
            if (edge_end >= counter) {
                unsigned int edge;

                edge_remaining = edge_end - counter;
                edge = (unsigned int)Kajyuu(fade->from_u, edge_remaining, fade->to_u, counter) << 4;
                sprite->vertex[GLYPH_TOP_RIGHT].uv.u = edge;
                sprite->vertex[GLYPH_BOTTOM_RIGHT].uv.u = edge;
                edge = (unsigned int)Kajyuu(fade->from_x, edge_remaining, fade->to_x, counter) << 4;
                sprite->vertex[GLYPH_TOP_RIGHT].xyz.x = edge;
                sprite->vertex[GLYPH_BOTTOM_RIGHT].xyz.x = edge;
            }
            fade->elapsed++;
        } else {
            sprite->primitive = GS_GLYPH_PRIM;
            sprite->vertex[GLYPH_TOP_LEFT].rgbaq =
                (sprite->vertex[GLYPH_TOP_LEFT].rgbaq & ~RGBAQ_ALPHA_MASK) | alpha_bits(GS_ALPHA_OPAQUE);
            sprite->vertex[GLYPH_TOP_RIGHT].rgbaq =
                (sprite->vertex[GLYPH_TOP_RIGHT].rgbaq & ~RGBAQ_ALPHA_MASK) | alpha_bits(GS_ALPHA_OPAQUE);
            sprite->vertex[GLYPH_BOTTOM_LEFT].rgbaq =
                (sprite->vertex[GLYPH_BOTTOM_LEFT].rgbaq & ~RGBAQ_ALPHA_MASK) | alpha_bits(GS_ALPHA_OPAQUE);
            sprite->vertex[GLYPH_BOTTOM_RIGHT].rgbaq =
                (sprite->vertex[GLYPH_BOTTOM_RIGHT].rgbaq & ~RGBAQ_ALPHA_MASK) | alpha_bits(GS_ALPHA_OPAQUE);
            fade->active = 0;
        }
    }
}
