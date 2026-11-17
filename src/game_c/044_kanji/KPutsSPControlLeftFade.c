#include "044_kanji.h"

#define ALPHA_MASK 0xffffffff00ffffffULL

typedef struct {
    unsigned short u, v;
    int pad;
} GlyphUV;

typedef struct {
    unsigned short x, y;
    unsigned int z;
} GlyphXYZ;

typedef struct {
    u64 rgbaq;
    GlyphUV uv;
    GlyphXYZ xyz;
} GlyphVertex;

/* The GIF payload begins at 0x20. VGT_TAG selects TEX0_2, PRIM,
 * and four RGBAQ/UV/XYZ2 vertices. */
typedef struct {
    u64 tex0, prim;
    GlyphVertex vertex[4];
} GlyphSprite;

static __inline__ int alpha_bits(int alpha)
{
    return (int)((unsigned int)alpha << 24);
}

void KPutsSPControlLeftFade(int id)
{
    SpAnim *p = &kc.sp_anim[id][1];
    GlyphSprite *sprite;
    int time, counter, half, rest, a, b, n;

    if (kc.sp_enabled && p->active) {
        sprite = (GlyphSprite *)KspbufSelect(1, id)->vertex;
        if (p->counter <= p->time) {
            sprite->prim = 0x35c;
            time = p->time;
            counter = p->counter;
            half = time / 2;
            rest = counter - half;
            if (half >= counter)
                rest = 0;
            half = time - half;
            a = Kajyuu(0, time - counter, 128, counter);
            b = Kajyuu(0, half - rest, 128, rest);
            sprite->vertex[0].rgbaq = (sprite->vertex[0].rgbaq & ALPHA_MASK) | alpha_bits(a);
            sprite->vertex[1].rgbaq = (sprite->vertex[1].rgbaq & ALPHA_MASK) | alpha_bits(b);
            sprite->vertex[2].rgbaq = (sprite->vertex[2].rgbaq & ALPHA_MASK) | alpha_bits(a);
            sprite->vertex[3].rgbaq = (sprite->vertex[3].rgbaq & ALPHA_MASK) | alpha_bits(b);
            n = p->time / 2;
            counter = p->counter;
            if (n >= counter) {
                half = n - counter;
                a = Kajyuu(p->from_x, half, p->to_x, counter) * 16;
                sprite->vertex[1].uv.u = a;
                sprite->vertex[3].uv.u = a;
                a = Kajyuu(p->from_y, half, p->to_y, counter) * 16;
                sprite->vertex[1].xyz.x = a;
                sprite->vertex[3].xyz.x = a;
            }
            p->counter++;
        } else {
            sprite->prim = 0x31c;
            sprite->vertex[0].rgbaq = (sprite->vertex[0].rgbaq & ALPHA_MASK) | alpha_bits(128);
            sprite->vertex[1].rgbaq = (sprite->vertex[1].rgbaq & ALPHA_MASK) | alpha_bits(128);
            sprite->vertex[2].rgbaq = (sprite->vertex[2].rgbaq & ALPHA_MASK) | alpha_bits(128);
            sprite->vertex[3].rgbaq = (sprite->vertex[3].rgbaq & ALPHA_MASK) | alpha_bits(128);
            p->active = 0;
        }
    }
}
