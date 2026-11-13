#include "078_timedisp.h"

typedef struct TDspSpr {
    unsigned char pad0[0x20];
    u64 clamp;
    unsigned char pad28[0x40 - 0x28];
    u64 rgbaq;
    unsigned char pad48[0xa8 - 0x48];
    unsigned short u0, v0;
    unsigned char padac[0xb8 - 0xac];
    unsigned short u1, v1;
    unsigned char padbc[0xd0 - 0xbc];
} TDspSpr;

extern unsigned char gVif1Packet[];
extern void sceVif1PkRef(void *, void *, int, int, int, int);

static __inline__ void tdsp_set_uv(TDspSpr *spr, int *p0, int *p1)
{
    spr->u0 = p0[0] * 16;
    spr->v0 = p0[1] * 16;
    spr->u1 = p1[0] * 16;
    spr->v1 = p1[1] * 16;
    spr->clamp = (u64)(p0[0] << 4) | (u64)(p1[1] - 1) << 34 | ((u64)((p1[0] - 1) << 14) | 0xa) | (u64)p0[1] << 24;
}

static __inline__ void tdsp_set_char(TDspSpr *spr, int c)
{
    int p0[2], p1[2];

    p0[0] = (c % 8) * 32;
    p0[1] = (c / 8) * 32;
    p1[0] = p0[0] + 32;
    p1[1] = p0[1] + 32;
    tdsp_set_uv(spr, p0, p1);
}

void TDSP_DrawNum(void)
{
    TDspSpr *spr;
    int i;

    if (TDspMode == 3)
        return;
    spr = (TDspSpr *)TDspPktFont[*(int *)0x70003ffc].spr;
    if (TDspMode == 0) {
        for (i = 0; i < 8; i++)
            tdsp_set_char(&spr[i], TDspCharaData[i]);
    } else {
        unsigned int t = TDspTime;
        unsigned int h = t / 3600;
        unsigned int m = t / 60 % 60;
        unsigned int c = t % 60 * 100 / 60;

        tdsp_set_char(&spr[0], h >= 10 ? h / 10 : 10);
        tdsp_set_char(&spr[1], h % 10);
        tdsp_set_char(&spr[2], 38);
        tdsp_set_char(&spr[3], m / 10);
        tdsp_set_char(&spr[4], m % 10);
        tdsp_set_char(&spr[5], 39);
        tdsp_set_char(&spr[6], c / 10);
        tdsp_set_char(&spr[7], c % 10);
    }
    if (TDspMode == 2) {
        for (i = 0; i < 8; i++)
            spr[i].rgbaq = 0x180808080ULL;
    } else {
        for (i = 0; i < 8; i++)
            spr[i].rgbaq = 0x1802010ffULL;
    }
    sceVif1PkRef(gVif1Packet + *(int *)0x70003ffc * 32, &TDspPktFont[*(int *)0x70003ffc], 0x69, 0, 0, 0);
}
