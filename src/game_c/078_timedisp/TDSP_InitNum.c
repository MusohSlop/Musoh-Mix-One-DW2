#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define TDSP_NUM_Y 44 /* PAL */
#else
#define TDSP_NUM_Y 40
#endif
#include "078_timedisp.h"

static __inline__ void TDSP_SetTexSize(struct TDspTex *t, int clut, int flag, int w, int h)
{
    t->w = w;
    t->h = h;
    t->clut = clut;
    t->flag = flag;
}

void TDSP_InitNum(void)
{
    int pos[2];
    struct TDspTex tex;
    int i, j;
    struct TDspSprPkt *spr;
    struct TDspPkt *pkt;

    TDspMode = 3;
    TDspTime = 0;
    for (i = 0; i < 2; i++) {
        pkt = &TDspPktFont[i];
        GSPRM_InitVif1Code(pkt, 0x68);
        for (j = 0; j < 8; j++) {
            spr = &pkt->spr[j];
            tex.x = pos[0] = 480 + j * 16;
            tex.y = pos[1] = TDSP_NUM_Y;
            tex.u = (TDspCharaData[j] % 8) * 32;
            tex.v = (TDspCharaData[j] / 8) * 32;
            TDSP_SetTexSize(&tex, 1, 1, 32, 32);
            GSPRM_InitSprtPacket(spr, (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[1 + 80].clut >> 6) << 37), &tex, 0xffff);
            spr->x = (gScreenX + ((unsigned short)pos[0] + 16)) << 4;
            spr->y = (gScreenY + (pos[1] + 16) / gResV_div) << 4;
            spr->z = 0xffff;
        }
    }
}
