#include "076_demomess.h"

void DMES_InitFont(void)
{
    DMesTexInfo info;
    DMesSprite *sprite;
    unsigned char *packet;
    int i, j, chara;

    DMesTimer = 0;
    for (i = 0; i < 2; i++) {
        packet = (unsigned char *)&DMesPktFont[i];
        GSPRM_InitVif1Code(packet, 117);
        sprite = (DMesSprite *)(packet + 16);
        j = 0;
        do {
            chara = DMesCharaData[j];
            info.x = DMesXYPos[j].x;
            info.y = DMesXYPos[j].y;
            info.u = (chara % 8) * 32;
            info.v = (chara / 8) * 32;
            info.width = 32;
            info.height = 32;
            info.palette = 1;
            info.flag = 0;
            GSPRM_InitSprtPacket(sprite,
                (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[81].words[0] >> 6) << 37),
                &info, 0xffff);
            sprite->x1 = (gScreenX + (DMesXYPos[j].x + 24)) << 4;
            sprite->y1 = (gScreenY + (DMesXYPos[j].y + 24) / gResV_div) << 4;
            sprite->z1 = 0xffff;
            sprite->alpha = 0x8000000044ULL;
            sprite++;
            j++;
        } while (j < 9);
    }
}
