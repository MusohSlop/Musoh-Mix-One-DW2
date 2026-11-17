#include "077_stgtitle.h"

typedef struct StgSprtPkt {
    char pad[160];
    u64 rgbaq;              /* 0xa0 */
    unsigned short u0, v0;  /* 0xa8 */
    int pad0;
    unsigned short x0, y0;  /* 0xb0 */
    unsigned z0;
    unsigned short u1, v1;  /* 0xb8 */
    int pad1;
    unsigned short x1, y1;  /* 0xc0 */
    unsigned z1;
    char pad2[8];
} StgSprtPkt;

typedef struct { char data[32]; } StgVifPacket;

extern volatile int gScreenX, gScreenY, gResV_div;
extern StgTexInfo StgTLBgTexInfo;
extern StgTexInfo StgTLFontTexInfo[2];
extern StgVifPacket gVif1Packet[2];
extern void sceVif1PkRef(void *, void *, int, int, int, int);

#define STGTL_DBUF_ID (*(int *)0x70003ffc)

static __inline__ void STGTL_SetXY(StgSprtPkt *spr, int *r, unsigned z, int a)
{
    spr->x0 = (gScreenX + (unsigned short)r[0]) << 4;
    spr->y0 = (gScreenY + r[1] / gResV_div) << 4;
    spr->z0 = z;
    spr->x1 = (gScreenX + (unsigned short)r[2]) << 4;
    spr->y1 = (gScreenY + r[3] / gResV_div) << 4;
    spr->z1 = z;
    spr->rgbaq = ((u64)a << 24) | 0x100808080ULL;
}

void STGTL_MoveDraw(int t)
{
    StgTLPacket *pkt = &StgTL_Pkt[STGTL_DBUF_ID];
    StgSprtPkt *spr = (StgSprtPkt *)&pkt->bg;
    StgTexInfo *d = &StgTLBgTexInfo;
    int r[4];
    int a, delta, k;

    if (t >= 0 && t < 256) {
        a = 128;
    } else if (t >= 256 && t < 288) {
        k = t - 256;
        delta = k * 2;
        a = (32 - k) * 4;
        r[0] = d->u + delta;
        r[0] = d->u + delta;
        r[1] = d->v + delta;
        spr->u0 = (unsigned short)r[0] << 4;
        r[2] = d->u + d->width - delta;
        spr->v0 = (unsigned short)r[1] << 4;
        r[3] = d->v + d->height - delta;
        spr->u1 = (unsigned short)r[2] << 4;
        spr->v1 = (unsigned short)r[3] << 4;
    } else {
        a = 0;
    }
    spr->x0 = (gScreenX - t) << 4;
    spr->y0 = (gScreenY + -t / gResV_div) << 4;
    spr->z0 = 1;
    spr->x1 = (gScreenX + (t + 640)) << 4;
    spr->y1 = (gScreenY + (t + 432) / gResV_div) << 4;
    spr->z1 = 1;
    spr->rgbaq = ((u64)a << 24) | 0x100808080ULL;

    spr = (StgSprtPkt *)&pkt->font[0];
    d = &StgTLFontTexInfo[0];
    if (t >= 0 && t < 64) {
        delta = 320 - t * 5;
        a = 128;
        r[0] = d->x - delta;
        r[1] = d->y - delta;
        r[2] = d->x + delta + d->width;
        r[3] = d->y + d->height;
    } else if (t >= 64 && t < 256) {
        a = 128;
        r[0] = d->x;
        r[1] = d->y;
        r[2] = d->x + d->width;
        r[3] = d->y + d->height;
    } else if (t >= 256 && t < 288) {
        k = t - 256;
        delta = k * 5;
        a = (32 - k) * 4;
        r[0] = d->x - delta;
        r[1] = d->y - delta;
        r[2] = d->x + delta + d->width;
        r[3] = d->y + d->height;
    } else {
        a = 0;
        r[0] = r[1] = 0;
        r[2] = r[3] = 0;
    }
    STGTL_SetXY(spr, r, 0xffff, a);

    spr = (StgSprtPkt *)&pkt->font[1];
    d = &StgTLFontTexInfo[1];
    if (t >= 32 && t < 96) {
        delta = 320 - (t - 32) * 5;
        a = 128;
        r[0] = d->x - delta;
        r[1] = d->y;
        r[2] = d->x + delta + d->width;
        r[3] = d->y + delta + d->height;
    } else if (t >= 96 && t < 256) {
        a = 128;
        r[0] = d->x;
        r[1] = d->y;
        r[2] = d->x + d->width;
        r[3] = d->y + d->height;
    } else if (t >= 256 && t < 288) {
        k = t - 256;
        delta = k * 5;
        a = (32 - k) * 4;
        r[0] = d->x - delta;
        r[1] = d->y;
        r[2] = d->x + delta + d->width;
        r[3] = d->y + delta + d->height;
    } else {
        a = 0;
        r[0] = r[1] = 0;
        r[2] = r[3] = 0;
    }
    STGTL_SetXY(spr, r, 0xffff, a);

    sceVif1PkRef(&gVif1Packet[STGTL_DBUF_ID], pkt, 40, 0, 0, 0);
}
