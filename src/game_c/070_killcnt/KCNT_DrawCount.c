/* killcnt.c: KCNT_DrawCount */
#include "069_setprim.h"
#include "230_libvifpk.h"

typedef unsigned long long u64;

enum {
    COUNT_DIGITS = 4,
    TRAIL_SPRITES = 4,
    LABEL_SPRITES = 3,
    FLASH_START = LABEL_SPRITES + COUNT_DIGITS * TRAIL_SPRITES,
    SPRITE_COUNT = FLASH_START + COUNT_DIGITS,
    BLANK_DIGIT = 10
};

typedef GsprmTexInfo TextureInfo;
typedef struct Corner { unsigned short u, v; int unused; unsigned short x, y; unsigned int z; } Corner;
typedef struct Sprite { GsprmEnv env; u64 tex0, prim, rgbaq; Corner corners[2]; u64 padding; } Sprite;
typedef struct Packet { unsigned int vif[4]; Sprite sprite[SPRITE_COUNT]; } Packet;
typedef union Coord { int i[4]; unsigned short h[8]; } Coord;

extern Packet KCntPkt[2];
extern TextureInfo KCntTexInfo[SPRITE_COUNT];
extern int KCntTimer, KCntBackUp, KCntFlushTime;
extern unsigned int KCntFlushNum;
extern sceVif1Packet gVif1Packet[2];

#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | \
     ((u64)(minv) << 24) | ((u64)(maxv) << 34))

#define set_position(s, c, X, Y, Z) { \
    (s)->corners[c].x = (gScreenX + (X)) << 4; \
    (s)->corners[c].y = (gScreenY + (Y) / gResV_div) << 4; \
    (s)->corners[c].z = (Z); \
}

static __inline__ void set_texture(Sprite *s, Coord *a, Coord *b)
{
    s->corners[0].u = a->h[0] << 4;
    s->corners[0].v = a->h[2] << 4;
    s->corners[1].u = b->h[0] << 4;
    s->corners[1].v = b->h[2] << 4;
    s->env.clamp.data = SCE_GS_SET_CLAMP(2, 2, a->i[0], b->i[0] - 1, a->i[1], b->i[1] - 1);
}

static __inline__ void set_texture_clamp_first(Sprite *s, Coord *a, Coord *b)
{
    s->env.clamp.data = SCE_GS_SET_CLAMP(2, 2, a->i[0], b->i[0] - 1, a->i[1], b->i[1] - 1);
    s->corners[0].u = a->h[0] << 4;
    s->corners[0].v = a->h[2] << 4;
    s->corners[1].u = b->h[0] << 4;
    s->corners[1].v = b->h[2] << 4;
}

void KCNT_DrawCount(void)
{
    Packet *packet;
    Sprite *s, *sp, *ts, *zs;
    TextureInfo *t, *info, *tt;
    Coord a, b;
    int pulse, offset, alpha, number, power, digit, timer, trail_timer, trail_step, i, j;
    unsigned int flush, count;
    int left, right, expand, top, bottom;
    u64 color;

    pulse = KCntTimer;
    {
        int flip = 16 - pulse;
        if (pulse >= 9)
            pulse = flip;
    }
    packet = &KCntPkt[*(int *)0x70003ffc];
    t = &KCntTexInfo[0];
    offset = pulse * 2;
    s = &packet->sprite[0];
    set_position(s, 0, (unsigned short)t->x - offset, t->y - offset, 0xffff);
    set_position(s, 1, (unsigned short)t->x + (unsigned short)t->w + offset,
                 t->y + offset + t->h, 0xffff);
    alpha = pulse * 12 + 128;
    s->rgbaq = (u64)alpha | ((u64)alpha << 8) | 0x180800000ULL;

    power = 1000;
    number = KCntBackUp;
    for (i = 0; i < COUNT_DIGITS; i++) {
        if (number > power - 1)
            digit = number / power % 10;
        else
            digit = (i == COUNT_DIGITS - 1) ? 0 : BLANK_DIGIT;
        timer = KCntTimer;
        for (j = 0; j < TRAIL_SPRITES; j++) {
            s = &packet->sprite[LABEL_SPRITES + i * TRAIL_SPRITES + j];
            t = &KCntTexInfo[LABEL_SPRITES + i * TRAIL_SPRITES + j];
            if (digit == BLANK_DIGIT || (!timer && j != TRAIL_SPRITES - 1)) {
                s->corners[0].x = 0;
                s->corners[0].y = 0;
                s->corners[0].z = 0;
                s->corners[1].x = 0;
                s->corners[1].y = 0;
                s->corners[1].z = 0;
            } else {
                trail_step = j + 1;
                trail_timer = KCntTimer;
                offset = trail_timer * (8 - j);
                trail_timer = trail_timer * 2;
                alpha = trail_step * 32 - trail_timer * trail_step;
                set_position(s, 0, (unsigned short)t->x - offset, t->y - offset, 0xffff);
                set_position(s, 1, (unsigned short)t->x + (unsigned short)t->w,
                             t->y + t->h, 0xffff);
                ((int *)&a)[0] = t->u + t->w * digit;
                s->corners[0].u = a.h[0] << 4;
                ((int *)&a)[1] = t->v;
                s->corners[0].v = a.h[2] << 4;
                ((int *)&b)[0] = ((int *)&a)[0] + t->w;
                s->corners[1].u = b.h[0] << 4;
                ((int *)&b)[1] = ((int *)&a)[1] + t->h;
                s->corners[1].v = b.h[2] << 4;
                s->env.clamp.data = SCE_GS_SET_CLAMP(2, 2, ((int *)&a)[0], ((int *)&b)[0] - 1, ((int *)&a)[1], ((int *)&b)[1] - 1);
                s->rgbaq = 0x100808080ULL | ((u64)alpha << 24);
            }
        }
        power /= 10;
    }

    if (KCntFlushTime == 0) {
        i = 0;
        zs = &packet->sprite[FLASH_START];
    zero_loop:
        zs->corners[0].x = 0;
        zs->corners[0].y = 0;
        zs->corners[0].z = 0;
        zs->corners[1].x = 0;
        zs->corners[1].y = 0;
        zs->corners[1].z = 0;
        zs++;
        if (++i < COUNT_DIGITS)
            goto zero_loop;
    } else {
        count = KCntFlushNum;
        if (count >= 1000)
            trail_timer = 68;
        else if (count >= 100)
            trail_timer = 8;
        else
            trail_timer = -52;
        flush = KCntFlushTime;
        if (flush <= 8) {
            alpha = flush * 16;
            offset = 0;
        } else if (flush <= 16) {
            alpha = 128;
            offset = 0;
        } else {
            alpha = (24 - flush) * 16;
            offset = (flush - 16) * 8;
        }
        right = trail_timer - offset * 2;
        info = &KCntTexInfo[FLASH_START];
        power = 1000;
        left = trail_timer + offset * 2;
        color = 0x100808080ULL | ((u64)alpha << 24);
        for (i = 0; i < COUNT_DIGITS; i++) {
            s = &packet->sprite[FLASH_START + i];
            if (KCntFlushNum > (unsigned int)(power - 1))
                digit = KCntFlushNum / (unsigned int)power % 10;
            else
                digit = (i == COUNT_DIGITS - 1) ? 0 : BLANK_DIGIT;
            if (digit == BLANK_DIGIT) {
                s->corners[0].x = 0;
                s->corners[0].y = 0;
                s->corners[0].z = 0;
                s->corners[1].x = 0;
                s->corners[1].y = 0;
                s->corners[1].z = 0;
            } else {
                int top_y, bottom_x;

                top = info->y - offset * 4;
                bottom = info->y + offset * 4 + 144;
                s->corners[0].x = (gScreenX + left) << 4;
                top_y = gScreenY;
                top_y += top / gResV_div;
                top_y <<= 4;
                s->corners[0].z = 0xffff;
                bottom_x = gScreenX + 120;
                s->corners[1].x = (bottom_x + right) << 4;
                s->corners[0].y = top_y;
                s->corners[1].y = (gScreenY + bottom / gResV_div) << 4;
                a.i[1] = info->v;
                a.i[0] = info->u + info->w * digit;
                b.i[0] = a.i[0] + info->w;
                b.i[1] = a.i[1] + info->h;
                set_texture(s, &a, &b);
                s->corners[1].z = 0xffff;
                s->rgbaq = color;
            }
            power /= 10;
            info++;
            left += 120;
            right += 120;
        }
    }
    sceVif1PkRef(&gVif1Packet[*(int *)0x70003ffc], (u_long128 *)packet,
                 sizeof(*packet) / sizeof(u_long128), 0, 0, 0);
}
