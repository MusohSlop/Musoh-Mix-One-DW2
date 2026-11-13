#include "071_gagedisp.h"

extern EnemyPacket GdEnPkt[2];
extern TextureInfo GdEnTexInfo[17];
extern int GdEnCorpsGageXYPos[];
extern unsigned int GdEnCorpsGageColor[];
extern int GdEnNameID, GdEnModelID, GdEnTeamID, GdEnUnitID, GdEnGroupeID, GdEnDispFlag;
extern int GdEnMaxLenNow, GdEnLifeLenNow, GdEnLifeLenTimer, GdEnCorpsNameID, GdEnCorpsMorale;

void GDISP_InitEnemy(void)
{
    int i, j;

    GdEnNameID = 256;
    GdEnModelID = 39;
    GdEnTeamID = 6;
    GdEnUnitID = 9;
    GdEnGroupeID = 255;
    GdEnDispFlag = 0;
    GdEnMaxLenNow = 0;
    GdEnLifeLenNow = 0;
    GdEnLifeLenTimer = 0;
    GdEnCorpsNameID = 0;
    GdEnCorpsMorale = 0;
    for (i = 0; i < 2; i++) {
        EnemyPacket *packet = &GdEnPkt[i];

        GSPRM_InitVif1Code(packet, 267);
        for (j = 0; j < 17; j++) {
            TextureInfo *info = &GdEnTexInfo[j];
            Sprite *sprite = &packet->sprites[j];

            GSPRM_InitSprtPacket(sprite, gdisp_texture_word(info->palette), info, 65535);
            if (j == 5) {
                sprite->alpha = 0x8000000044ULL;
                sprite->color = 0x140808080ULL;
            } else if (j == 1) {
                sprite->alpha = 0x8000000044ULL;
                sprite->color = 0x160808080ULL;
            }
        }
        MKNJ_SetCharaName(packet->name, 0, 1, 72, 50, 65535, 24);
        MKNJ_SetCharaName(packet->corps, 0, 2, 72, 32, 65535, 16);
        GSPRM_InitGourPacket(packet->gage, GdEnCorpsGageXYPos, 65535, GdEnCorpsGageColor);
    }
}
