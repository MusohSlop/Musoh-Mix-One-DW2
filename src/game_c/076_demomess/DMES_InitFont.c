#include "069_setprim.h"

typedef struct {
    GsprmSprtPacket packet;
    u_long64 padding;
} DMesSprite;

typedef struct {
    unsigned int vif[4];
    DMesSprite sprite[9];
} DMesPacket;

typedef struct { int x, y; } DMesXY;
typedef struct { u_long64 address; u_long64 reserved[3]; } DMesClut;

extern int DMesCharaData[9];
extern DMesXY DMesXYPos[9];
extern int DMesTimer;
extern DMesPacket DMesPktFont[2];
extern DMesClut *gulClutData;
extern u_long64 sprt_tex0;
extern void GSPRM_InitVif1Code(unsigned int *packet, unsigned int count);
extern void GSPRM_InitSprtPacket(GsprmSprtPacket *sprite, u_long64 tex0,
                               GsprmTexInfo *info, int z);

void DMES_InitFont(void)
{
    GsprmTexInfo info;
    DMesSprite *sprite;
    DMesPacket *packet;
    int i, j, chara;
    const int *glyph;

    DMesTimer = 0;
    for (i = 0; i < 2; i++) {
        packet = &DMesPktFont[i];
        GSPRM_InitVif1Code(packet->vif, sizeof(packet->sprite) / sizeof(packet->vif));
        sprite = packet->sprite;
        j = 0;
        glyph = DMesCharaData;
        do {
            const DMesXY *position = &DMesXYPos[j];
            int row;

            chara = *glyph++;
            row = chara / 8;
            info.u = (chara - row * 8) * 32;
            info.w = 32;
            info.x = position->x;
            info.y = position->y;
            info.v = row * 32;
            info.clut = 1;
            info.h = 32;
            info.filter = 0;
            j++;
            GSPRM_InitSprtPacket(&sprite->packet,
                (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[81].address >> 6) << 37),
                &info, 0xffff);
            sprite->packet.xyz1.x = (gScreenX + ((unsigned short)position->x + 24)) << 4;
            sprite->packet.xyz1.y = (gScreenY + (position->y + 24) / gResV_div) << 4;
            sprite->packet.xyz1.z = 0xffff;
            sprite->packet.env.alpha.data = 0x8000000044ULL;
            sprite++;
        } while (j < 9);
    }
}
