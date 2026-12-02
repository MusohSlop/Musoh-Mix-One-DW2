#include "frame_parity.h"
#include "region.h"
/* Europe runs at 50 Hz: frame counts x5/6, rounded to nearest. */
#if DW2_PAL
#define FR(n) (((n)*5+3)/6)
#define STGTL_FADE_A(k) ((FR(288) - FR(256) - (k)) * 128 / (FR(288) - FR(256)))
#else
#define FR(n) (n)
#define STGTL_FADE_A(k) ((32 - (k)) * 4)
#endif
#if DW2_REGION >= DW2_REGION_EU
#define STGTL_BG_Y1 512 /* PAL: 512 lines */
#else
#define STGTL_BG_Y1 432
#endif
#include "069_setprim.h"
#include "230_libvifpk.h"

typedef struct {
    unsigned short x, y;
    unsigned int z;
} StgGsXYZ;

typedef struct {
    GsprmEnv env;
    u_long64 tex0, prim, rgbaq;
    GsprmUV uv0;
    StgGsXYZ xyz0;
    GsprmUV uv1;
    StgGsXYZ xyz1;
} StgSprtPkt;

/* Each GS sprite slot has an eight-byte pad. */
typedef struct {
    StgSprtPkt gs;
    u_long64 pad;
} StgDrawSprite;

typedef struct {
    unsigned int vif[4];
    StgDrawSprite bg, font[2];
} StgDrawPacket;

extern StgDrawPacket StgTL_Pkt[2];
extern GsprmTexInfo StgTLBgTexInfo;
extern GsprmTexInfo StgTLFontTexInfo[2];
extern sceVif1Packet gVif1Packet[2];

#define STGTL_DBUF_ID (DW2_FRAME_PARITY)

static __inline__ void STGTL_SetXY(StgSprtPkt *spr, int *r, unsigned z, int a)
{
    spr->xyz0.x = (gScreenX + (unsigned short)r[0]) << 4;
    spr->xyz0.y = (gScreenY + r[1] / gResV_div) << 4;
    spr->xyz0.z = z;
    spr->xyz1.x = (gScreenX + (unsigned short)r[2]) << 4;
    spr->xyz1.y = (gScreenY + r[3] / gResV_div) << 4;
    spr->xyz1.z = z;
    spr->rgbaq = GSPRM_RGBAQ(128, 128, 128, a, 1);
}

void STGTL_MoveDraw(int t)
{
    StgDrawPacket *pkt = &StgTL_Pkt[STGTL_DBUF_ID];
    StgSprtPkt *spr = &pkt->bg.gs;
    GsprmTexInfo *d = &StgTLBgTexInfo;
    int r[4];
    int a, delta, k;

    if (t >= 0 && t < FR(256)) {
        a = 128;
    } else if (t >= FR(256) && t < FR(288)) {
        k = t - FR(256);
#if DW2_REGION < DW2_REGION_EU
        a = STGTL_FADE_A(k);
#endif
        r[0] = d->u + k * 2;
        r[0] = d->u + k * 2;
        r[1] = d->v + k * 2;
        spr->uv0.u = (unsigned short)r[0] << 4;
        r[2] = d->u + d->w - k * 2;
        spr->uv0.v = (unsigned short)r[1] << 4;
        r[3] = d->v + d->h - k * 2;
        spr->uv1.u = (unsigned short)r[2] << 4;
        spr->uv1.v = (unsigned short)r[3] << 4;
#if DW2_REGION >= DW2_REGION_EU
        /* Europe computes the fade (a divide) after the coordinates. */
        a = STGTL_FADE_A(k);
#endif
    } else {
        a = 0;
    }
    spr->xyz0.x = (gScreenX - t) << 4;
    spr->xyz0.y = (gScreenY + -t / gResV_div) << 4;
    spr->xyz0.z = 1;
    spr->xyz1.x = (gScreenX + (t + 640)) << 4;
    spr->xyz1.y = (gScreenY + (t + STGTL_BG_Y1) / gResV_div) << 4;
    spr->xyz1.z = 1;
    spr->rgbaq = GSPRM_RGBAQ(128, 128, 128, a, 1);

    spr = &pkt->font[0].gs;
    d = &StgTLFontTexInfo[0];
    if (t >= 0 && t < FR(64)) {
        delta = FR(64) * 5 - t * 5;
        a = 128;
        r[0] = d->x - delta;
        r[1] = d->y - delta;
        r[2] = d->x + delta + d->w;
        r[3] = d->y + d->h;
    } else if (t >= FR(64) && t < FR(256)) {
        a = 128;
        r[0] = d->x;
        r[1] = d->y;
        r[2] = d->x + d->w;
        r[3] = d->y + d->h;
    } else if (t >= FR(256) && t < FR(288)) {
        k = t - FR(256);
        delta = k * 5;
#if DW2_REGION < DW2_REGION_EU
        a = STGTL_FADE_A(k);
#endif
        r[0] = d->x - delta;
        r[1] = d->y - delta;
        r[2] = d->x + delta + d->w;
        r[3] = d->y + d->h;
#if DW2_REGION >= DW2_REGION_EU
        /* Europe computes the fade (a divide) after the coordinates. */
        a = STGTL_FADE_A(k);
#endif
    } else {
        a = 0;
        r[0] = r[1] = 0;
        r[2] = r[3] = 0;
    }
    STGTL_SetXY(spr, r, 0xffff, a);

    spr = &pkt->font[1].gs;
    d = &StgTLFontTexInfo[1];
    if (t >= FR(32) && t < FR(96)) {
        delta = FR(64) * 5 - (t - FR(32)) * 5;
        a = 128;
        r[0] = d->x - delta;
        r[1] = d->y;
        r[2] = d->x + delta + d->w;
        r[3] = d->y + delta + d->h;
    } else if (t >= FR(96) && t < FR(256)) {
        a = 128;
        r[0] = d->x;
        r[1] = d->y;
        r[2] = d->x + d->w;
        r[3] = d->y + d->h;
    } else if (t >= FR(256) && t < FR(288)) {
        k = t - FR(256);
        delta = k * 5;
#if DW2_REGION < DW2_REGION_EU
        a = STGTL_FADE_A(k);
#endif
        r[0] = d->x - delta;
        r[1] = d->y;
        r[2] = d->x + delta + d->w;
        r[3] = d->y + delta + d->h;
#if DW2_REGION >= DW2_REGION_EU
        /* Europe computes the fade (a divide) after the coordinates. */
        a = STGTL_FADE_A(k);
#endif
    } else {
        a = 0;
        r[0] = r[1] = 0;
        r[2] = r[3] = 0;
    }
    STGTL_SetXY(spr, r, 0xffff, a);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the title as the renderer's draws: the background, then the two letters' sprites */
        d2_open(pkt, sizeof(*pkt) / sizeof(u_long128));
        d2s_sprite(&pkt->bg.gs);
        d2s_sprite(&pkt->font[0].gs);
        d2s_sprite(&pkt->font[1].gs);
        d2_close(&gVif1Packet[STGTL_DBUF_ID]);
    }
#else
    sceVif1PkRef(&gVif1Packet[STGTL_DBUF_ID], (u_long128 *)pkt,
                 sizeof(*pkt) / sizeof(u_long128), 0, 0, 0);
#endif
}
