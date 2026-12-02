#include "frame_parity.h"
#include "region.h"
/* Europe runs at 50 Hz: frame counts x5/6. */
#if DW2_PAL
#define FR(n) ((n)*5/6)
#else
#define FR(n) (n)
#endif
#include "078_timedisp.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif

typedef struct TDspSpr {
    unsigned char pad0[0x20];
    u64 clamp;
    unsigned char pad28[0xa0 - 0x28];
    u64 rgbaq;
    unsigned short u0, v0;
    unsigned char padac[0xb8 - 0xac];
    unsigned short u1, v1;
    unsigned char padbc[0xd0 - 0xbc];
} TDspSpr;

extern unsigned char gVif1Packet[];
extern void sceVif1PkRef(void *, void *, int, int, int, int);

#define GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv) \
    ((u64)(wms) | ((u64)(wmt) << 2) | ((u64)(minu) << 4) | ((u64)(maxu) << 14) | \
     ((u64)(minv) << 24) | ((u64)(maxv) << 34))

static __inline__ void tdsp_set_uv(TDspSpr *spr, int uv[2][4])
{
    spr->u0 = uv[0][0] << 4;
    spr->v0 = uv[0][1] << 4;
    spr->u1 = uv[1][0] << 4;
    spr->v1 = uv[1][1] << 4;
}

static __inline__ void tdsp_set_char(TDspSpr *spr, int c)
{
    int uv[2][4];

    uv[0][0] = (c % 8) * 32;
    uv[0][1] = (c / 8) * 32;
    uv[1][0] = uv[0][0] + 32;
    uv[1][1] = uv[0][1] + 32;
    tdsp_set_uv(spr, uv);
    spr->clamp = GS_SET_CLAMP(2, 2, uv[0][0], uv[1][0] - 1, uv[0][1], uv[1][1] - 1);
}

void TDSP_DrawNum(void)
{
    struct TDspPkt *pkt;
    int i;

    if (TDspMode == 3)
        return;
    pkt = &TDspPktFont[DW2_FRAME_PARITY];
    if (TDspMode == 0) {
        for (i = 0; i < 8; i++)
            tdsp_set_char((TDspSpr *)&pkt->spr[i], TDspCharaData[i]);
    } else {
        unsigned int t = TDspTime;
        unsigned int h = t / FR(3600);
        unsigned int m = t / FR(60) % 60;
        unsigned int c = t % FR(60) * 100 / FR(60);
        TDspSpr *spr;

        spr = (TDspSpr *)&pkt->spr[0];
        tdsp_set_char(spr, h >= 10 ? h / 10 : 10);
        spr = (TDspSpr *)&pkt->spr[1];
        tdsp_set_char(spr, h % 10);
        spr = (TDspSpr *)&pkt->spr[2];
        tdsp_set_char(spr, 38);
        spr = (TDspSpr *)&pkt->spr[3];
        tdsp_set_char(spr, m / 10);
        spr = (TDspSpr *)&pkt->spr[4];
        tdsp_set_char(spr, m % 10);
        spr = (TDspSpr *)&pkt->spr[5];
        tdsp_set_char(spr, 39);
        spr = (TDspSpr *)&pkt->spr[6];
        tdsp_set_char(spr, c / 10);
        spr = (TDspSpr *)&pkt->spr[7];
        tdsp_set_char(spr, c % 10);
    }
    if (TDspMode == 2) {
        for (i = 0; i < 8; i++)
            ((TDspSpr *)&pkt->spr[i])->rgbaq = 0x180808080ULL;
    } else {
        for (i = 0; i < 8; i++)
            ((TDspSpr *)&pkt->spr[i])->rgbaq = 0x1802010ffULL;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the clock as the renderer's draws: eight sprites */
        d2_open(pkt, 0x69);
        for (i = 0; i < 8; i++)
            d2s_sprite(&pkt->spr[i]);
        d2_close(gVif1Packet + DW2_FRAME_PARITY * 32);
    }
#else
    sceVif1PkRef(gVif1Packet + DW2_FRAME_PARITY * 32, pkt, 0x69, 0, 0, 0);
#endif
}
