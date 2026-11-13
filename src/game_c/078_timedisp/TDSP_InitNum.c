#include "078_timedisp.h"

void TDSP_InitNum(void)
{
    int pos[2];
    struct TDspTex tex;
    int i, j;
    struct TDspSprPkt *spr;

    TDspMode = 3;
    TDspTime = 0;
    for (i = 0; i < 2; i++) {
        GSPRM_InitVif1Code(&TDspPktFont[i], 0x68);
        spr = TDspPktFont[i].spr;
        for (j = 0; j < 8; j++, spr++) {
            tex.x = pos[0] = 480 + j * 16;
            tex.y = pos[1] = 40;
            tex.u = (TDspCharaData[j] % 8) * 32;
            tex.v = (TDspCharaData[j] / 8) * 32;
            tex.w = 32;
            tex.h = 32;
            tex.clut = 1;
            tex.flag = 1;
            GSPRM_InitSprtPacket(spr, (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[tex.clut + 80].clut >> 6) << 37), &tex, 0xffff);
            spr->x = (gScreenX + ((unsigned short)pos[0] + 16)) * 16;
            spr->y = (gScreenY + (pos[1] + 16) / gResV_div) * 16;
            spr->z = 0xffff;
        }
    }
}
