#include "region.h"
/* France and Germany: 15 / 12 demo-message letters (9 elsewhere), x offset 16 / 20 (24 elsewhere). */
#if DW2_REGION == DW2_REGION_FR
#define DMES_N 15
#elif DW2_REGION == DW2_REGION_DE
#define DMES_N 12
#else
#define DMES_N 9
#endif
#if DW2_REGION == DW2_REGION_FR
#define DMES_OFS 16
#elif DW2_REGION == DW2_REGION_DE
#define DMES_OFS 20
#else
#define DMES_OFS 24
#endif
#include "069_setprim.h"

typedef struct {
    GsprmSprtPacket packet;
    u_long64 padding;
} DMesSprite;

typedef struct {
    unsigned int vif[4];
    DMesSprite sprite[DMES_N];
} DMesPacket;

typedef struct { int x, y; } DMesXY;
typedef struct { u_long64 address; u_long64 reserved[3]; } DMesClut;

extern int DMesCharaData[DMES_N];
extern DMesXY DMesXYPos[DMES_N];
extern int DMesTimer;
extern DMesPacket DMesPktFont[2];
extern DMesClut *gulClutData;
extern u_long64 sprt_tex0;
extern void GSPRM_InitVif1Code(unsigned int *packet, unsigned int count);
extern void GSPRM_InitSprtPacket(GsprmSprtPacket *sprite, u_long64 tex0,
                               GsprmTexInfo *info, int z);

static __inline__ void DMES_SetTexSize(GsprmTexInfo *t, int clut, int filter, int w, int h)
{
    t->w = w;
    t->h = h;
    t->clut = clut;
    t->filter = filter;
}

void DMES_InitFont(void)
{
    GsprmTexInfo info;
    DMesSprite *sprite;
    DMesPacket *packet;
    int i, j;
    DMesXY *pos;

    DMesTimer = 0;
    for (i = 0; i < 2; i++) {
        packet = &DMesPktFont[i];
        GSPRM_InitVif1Code(packet->vif, DMES_N * 13);
        for (j = 0; j < DMES_N; j++) {
            sprite = &packet->sprite[j];
            pos = &DMesXYPos[j];
            info.x = pos->x;
            info.y = pos->y;
            info.u = (DMesCharaData[j] % 8) * 32;
            info.v = (DMesCharaData[j] / 8) * 32;
            DMES_SetTexSize(&info, 1, 0, 32, 32);
            GSPRM_InitSprtPacket(&sprite->packet, (sprt_tex0 & 0xfff8001fffffffffULL) | ((gulClutData[1 + 80].address >> 6) << 37), &info, 0xffff);
            sprite->packet.xyz1.x = (gScreenX + ((unsigned short)pos->x + DMES_OFS)) << 4;
            sprite->packet.xyz1.y = (gScreenY + (pos->y + 24) / gResV_div) << 4;
            sprite->packet.xyz1.z = 0xffff;
            sprite->packet.env.alpha.data = 0x8000000044ULL;
        }
    }
}
