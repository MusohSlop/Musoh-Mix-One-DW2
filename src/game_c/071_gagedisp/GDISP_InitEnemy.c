#include "071_gagedisp.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU /* PAL screen: 2 lines lower */
#define GD_EN_NAME_Y 52
#define GD_EN_CORPS_Y 34
#else
#define GD_EN_NAME_Y 50
#define GD_EN_CORPS_Y 32
#endif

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

        GSPRM_InitVif1Code(packet, (sizeof(EnemyPacket) - 16) / 16);
        for (j = 0; j < GD_EN_SPRITES; j++) {
            TextureInfo *info = &GdEnTexInfo[j];
            Sprite *sprite = &packet->sprites[j];

            GSPRM_InitSprtPacket(sprite, gdisp_texture_word(info->palette), info, 65535);
            if (j == 5) {
                sprite->alpha = 0x8000000044ULL;
                sprite->color = 0x140808080ULL;
            } else if (j == 1) {
                sprite->alpha = 0x8000000044ULL;
                sprite->color = 0x160808080ULL;
#if DW2_REGION >= DW2_REGION_US
                sprite->x0 = (gScreenX + info->x) << 4;
                sprite->y0 = (gScreenY + info->y / gResV_div) << 4;
                sprite->z0 = 65535;
                sprite->x1 = (gScreenX + (info->x + info->width) + 68) << 4;
                sprite->y1 = (gScreenY + (info->y + info->height) / gResV_div) << 4;
                sprite->z1 = 65535;
#endif
            }
        }
        MKNJ_SetCharaName(packet->name, 0, 1, 72, GD_EN_NAME_Y, 65535, GD_EN_NAME_SET);
        MKNJ_SetCharaName(packet->corps, 0, 2, 72, GD_EN_CORPS_Y, 65535, GD_EN_CORPS_SET);
        GSPRM_InitGourPacket(packet->gage, GdEnCorpsGageXYPos, 65535, GdEnCorpsGageColor);
    }
}
