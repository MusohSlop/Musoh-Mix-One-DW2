#include "077_stgtitle.h"
#include "069_setprim.h"
#include "230_libvifpk.h"

typedef struct {
    unsigned short x, y;
    unsigned int z;
} StgGsXYZ;

typedef struct {
    GsprmEnv env;
    u64 tex0, prim, rgbaq;
    GsprmUV uv0;
    StgGsXYZ xyz0;
    GsprmUV uv1;
    StgGsXYZ xyz1;
} StgSprtPkt;

/* Each GS sprite slot has an eight-byte pad. */
typedef struct {
    StgSprtPkt gs;
    u64 pad;
} StgDrawSprite;

typedef struct {
    unsigned int vif[4];
    StgDrawSprite bg, font[2];
} StgDrawPacket;

extern volatile int gScreenX, gScreenY, gResV_div;
extern StgTexInfo StgTLBgTexInfo;
extern StgTexInfo StgTLFontTexInfo[2];
extern sceVif1Packet gVif1Packet[2];

#define STGTL_DBUF_ID (*(int *)0x70003ffc)

static __inline__ void STGTL_SetXY(StgSprtPkt *spr, int *r, unsigned z, int a)
{
    spr->xyz0.x = (gScreenX + (unsigned short)r[0]) << 4;
    spr->xyz0.y = (gScreenY + r[1] / gResV_div) << 4;
    spr->xyz0.z = z;
    spr->xyz1.x = (gScreenX + (unsigned short)r[2]) << 4;
    spr->xyz1.y = (gScreenY + r[3] / gResV_div) << 4;
    spr->xyz1.z = z;
    spr->rgbaq = ((u64)a << 24) | 0x100808080ULL;
}

void STGTL_MoveDraw(int t)
{
    StgDrawPacket *pkt = &((StgDrawPacket *)StgTL_Pkt)[STGTL_DBUF_ID];
    StgSprtPkt *spr = &pkt->bg.gs;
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
        spr->uv0.u = (unsigned short)r[0] << 4;
        r[2] = d->u + d->width - delta;
        spr->uv0.v = (unsigned short)r[1] << 4;
        r[3] = d->v + d->height - delta;
        spr->uv1.u = (unsigned short)r[2] << 4;
        spr->uv1.v = (unsigned short)r[3] << 4;
    } else {
        a = 0;
    }
    spr->xyz0.x = (gScreenX - t) << 4;
    spr->xyz0.y = (gScreenY + -t / gResV_div) << 4;
    spr->xyz0.z = 1;
    spr->xyz1.x = (gScreenX + (t + 640)) << 4;
    spr->xyz1.y = (gScreenY + (t + 432) / gResV_div) << 4;
    spr->xyz1.z = 1;
    spr->rgbaq = ((u64)a << 24) | 0x100808080ULL;

    spr = &pkt->font[0].gs;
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

    spr = &pkt->font[1].gs;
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

    sceVif1PkRef(&gVif1Packet[STGTL_DBUF_ID], (u_long128 *)pkt, 40, 0, 0, 0);
}
