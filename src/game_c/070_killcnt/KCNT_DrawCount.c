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
    Sprite *s, *sp;
    TextureInfo *t, *info;
    Coord a, b;
    int pulse, offset, alpha, number, power, digit, timer, trail_timer, trail_step, i, j;
    unsigned int flush, count;
    int left, right, expand, top, bottom;
    u64 color;

    timer = KCntTimer;
    pulse = 16 - timer;
    if (timer < 9)
        pulse = timer;
    packet = &KCntPkt[*(int *)0x70003ffc];
    t = &KCntTexInfo[0];
    offset = pulse * 2;
    s = &packet->sprite[0];
    set_position(s, 0, (unsigned short)t->x - offset, t->y - offset, 0xffff);
    set_position(s, 1, (unsigned short)t->x + (unsigned short)t->w + offset,
                 t->y + t->h + offset, 0xffff);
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
                a.i[0] = t->u + t->w * digit;
                a.i[1] = t->v;
                b.i[0] = a.i[0] + t->w;
                b.i[1] = a.i[1] + t->h;
                set_texture_clamp_first(s, &a, &b);
                s->rgbaq = 0x100808080ULL | ((u64)alpha << 24);
            }
        }
        power /= 10;
    }

    if (KCntFlushTime == 0) {
        for (i = 0; i != COUNT_DIGITS; i++) {
            s = &packet->sprite[FLASH_START + i];
            s->corners[0].x = 0;
            s->corners[0].y = 0;
            s->corners[0].z = 0;
            s->corners[1].x = 0;
            s->corners[1].y = 0;
            s->corners[1].z = 0;
        }
    } else {
        count = KCntFlushNum;
        if (count >= 1000)
            offset = 68;
        else if (count >= 100)
            offset = 8;
        else
            offset = -52;
        flush = KCntFlushTime;
        if (flush <= 8) {
            alpha = flush * 16;
            expand = 0;
        } else if (flush <= 16) {
            alpha = 128;
            expand = 0;
        } else {
            alpha = (24 - flush) * 16;
            expand = (flush - 16) * 8;
        }
        right = offset - expand * 2;
        info = &KCntTexInfo[FLASH_START];
        power = 1000;
        left = offset + expand * 2;
        color = 0x100808080ULL | ((u64)alpha << 24);
        expand *= 4;
        for (i = 0; i < COUNT_DIGITS; i++) {
            sp = &packet->sprite[FLASH_START + i];
            if (KCntFlushNum > (unsigned int)(power - 1))
                digit = KCntFlushNum / (unsigned int)power % 10;
            else
                digit = (i == COUNT_DIGITS - 1) ? 0 : BLANK_DIGIT;
            if (digit == BLANK_DIGIT) {
                sp->corners[0].x = 0;
                sp->corners[0].y = 0;
                sp->corners[0].z = 0;
                sp->corners[1].x = 0;
                sp->corners[1].y = 0;
                sp->corners[1].z = 0;
            } else {
                int top_y;

                top = info->y - expand;
                bottom = info->y + expand + 144;
                sp->corners[0].x = (gScreenX + left) << 4;
                top_y = (gScreenY + top / gResV_div) << 4;
                sp->corners[0].z = 0xffff;
                sp->corners[1].x = (gScreenX + right + 120) << 4;
                sp->corners[0].y = top_y;
                sp->corners[1].y = (gScreenY + bottom / gResV_div) << 4;
                a.i[1] = info->v;
                a.i[0] = info->u + info->w * digit;
                b.i[0] = a.i[0] + info->w;
                b.i[1] = a.i[1] + info->h;
                set_texture(sp, &a, &b);
                sp->corners[1].z = 0xffff;
                sp->rgbaq = color;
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
