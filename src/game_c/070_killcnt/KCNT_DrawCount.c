/* killcnt.c: KCNT_DrawCount */
typedef unsigned long long u64;

typedef struct TextureInfo { int x, y, u, v, width, height, palette, other; } TextureInfo;
typedef struct Corner { unsigned short u, v; int unused; unsigned short x, y; int z; } Corner;
typedef struct Sprite { u64 header[20]; u64 color; Corner corners[2]; u64 tail; } Sprite;
typedef struct Packet { char header[16]; Sprite sprite[23]; } Packet;
typedef union Coord { int i[4]; unsigned short h[8]; } Coord;

extern Packet KCntPkt[2];
extern TextureInfo KCntTexInfo[23];
extern int KCntTimer, KCntBackUp;
extern unsigned int KCntFlushTime, KCntFlushNum;
extern volatile int gScreenX, gScreenY, gResV_div;
extern char gVif1Packet[2][32];
extern void sceVif1PkRef(void *, void *, int, int, int, int);

#define SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | \
     ((u64)(minv) << 24) | ((u64)(maxv) << 34))

static __inline__ void set_position(Corner *c, int x, int y, int z)
{
    c->x = (gScreenX + x) << 4;
    c->y = (gScreenY + y / gResV_div) << 4;
    c->z = z;
}

static __inline__ void set_texture(Sprite *s, Coord *a, Coord *b)
{
    s->corners[0].u = a->h[0] << 4;
    s->corners[0].v = a->h[2] << 4;
    s->corners[1].u = b->h[0] << 4;
    s->corners[1].v = b->h[2] << 4;
    s->header[4] = SCE_GS_SET_CLAMP(2, 2, a->i[0], b->i[0] - 1, a->i[1], b->i[1] - 1);
}

void KCNT_DrawCount(void)
{
    Packet *packet;
    Sprite *s;
    TextureInfo *t;
    Coord a, b;
    int pulse, offset, alpha, number, power, digit, timer, i, j;
    unsigned int flush, count;
    int left, right, expand;
    u64 color;

    pulse = KCntTimer;
    if (pulse >= 9)
        pulse = 16 - pulse;
    offset = pulse * 2;
    packet = &KCntPkt[*(int *)0x70003ffc];
    s = &packet->sprite[0];
    t = &KCntTexInfo[0];
    set_position(&s->corners[0], (unsigned short)t->x - offset, t->y - offset, 0xffff);
    set_position(&s->corners[1], (unsigned short)t->x + (unsigned short)t->width + offset,
                 t->y + t->height + offset, 0xffff);
    alpha = pulse * 12 + 128;
    s->color = (u64)alpha | ((u64)alpha << 8) | 0x180800000ULL;

    number = KCntBackUp;
    power = 1000;
    for (i = 0; i < 4; i++) {
        if (number > power - 1)
            digit = number / power % 10;
        else
            digit = (i == 3) ? 0 : 10;
        timer = KCntTimer;
        for (j = 0; j < 4; j++) {
            s = &packet->sprite[i * 4 + j + 3];
            t = &KCntTexInfo[i * 4 + j + 3];
            if (digit == 10 || (!timer && j != 3)) {
                s->corners[1].z = 0;
                s->corners[0].x = 0;
                s->corners[0].y = 0;
                s->corners[0].z = 0;
                s->corners[1].x = 0;
                s->corners[1].y = 0;
            } else {
                offset = KCntTimer * (8 - j);
                alpha = (j + 1) * 32 - KCntTimer * 2 * (j + 1);
                set_position(&s->corners[0], (unsigned short)t->x - offset, t->y - offset, 0xffff);
                set_position(&s->corners[1], (unsigned short)t->x + (unsigned short)t->width,
                             t->y + t->height, 0xffff);
                a.i[0] = t->u + t->width * digit;
                a.i[1] = t->v;
                b.i[0] = a.i[0] + t->width;
                b.i[1] = a.i[1] + t->height;
                set_texture(s, &a, &b);
                s->color = 0x100808080ULL | ((u64)alpha << 24);
            }
        }
        power /= 10;
    }

    flush = KCntFlushTime;
    if (flush == 0) {
        for (i = 0; i < 4; i++) {
            s = &packet->sprite[19 + i];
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
        color = 0x100808080ULL | ((u64)alpha << 24);
        left = offset + expand * 2;
        right = offset - expand * 2;
        expand *= 4;
        count = KCntFlushNum;
        power = 1000;
        s = &packet->sprite[19];
        t = &KCntTexInfo[19];
        for (i = 0; i < 4; i++) {
            if (count > (unsigned int)(power - 1))
                digit = count / (unsigned int)power % 10;
            else
                digit = (i == 3) ? 0 : 10;
            if (digit == 10) {
                s->corners[0].x = 0;
                s->corners[0].y = 0;
                s->corners[0].z = 0;
                s->corners[1].x = 0;
                s->corners[1].y = 0;
                s->corners[1].z = 0;
            } else {
                set_position(&s->corners[0], left, t->y - expand, 0xffff);
                set_position(&s->corners[1], right + 120, t->y + expand + 144, 0xffff);
                a.i[1] = t->v;
                b.i[1] = a.i[1] + t->height;
                a.i[0] = t->u + t->width * digit;
                b.i[0] = a.i[0] + t->width;
                set_texture(s, &a, &b);
                s->color = color;
            }
            power /= 10;
            s++;
            t++;
            left += 120;
            right += 120;
        }
    }
    sceVif1PkRef(gVif1Packet[*(int *)0x70003ffc], packet, 300, 0, 0, 0);
}
