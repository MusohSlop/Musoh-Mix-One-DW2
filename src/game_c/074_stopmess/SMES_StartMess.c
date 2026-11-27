#include "region.h"
/* Europe: PAL screen is 512 lines, the message band sits 32 lines lower (the hide band 32 taller). */
#if DW2_REGION >= DW2_REGION_EU
#define SMES_Y(n) ((n) + 32)
#else
#define SMES_Y(n) (n)
#endif
/* stopmess.c: SMES_StartMess */
#include "069_setprim.h"

typedef struct SMesFontPacket {
    GsprmSprtPacket gs;
    u_long64 padding;
} SMesFontPacket;

typedef struct SMesPacket {
    unsigned int vif[4];
    GsprmTilePacket base;
    GsprmTilePacket hide[2];
    SMesFontPacket font[2];
    GsprmTilePacket line[2];
} SMesPacket;

enum { SMES_PLAYER_DEAD, SMES_STAGE_CLEAR, SMES_GAME_OVER };
enum { GAME_PLAYER_DEAD = 0x20, GAME_SCENARIO_CLEARED = 0x80 };

extern int gGameMode, SMES_Type;
typedef struct SMesTexUV {
    int u, v;
} SMesTexUV;

extern SMesTexUV SMES_TexUV[4];
/* The stage texture pair occupies the fourth row. */
extern u_long64 SMES_Tex0[4][2];
extern SMesPacket SMMesPkt[2];
extern int SMES_BaseXY[2], SMES_BaseWH[2], SMES_BaseCol[4];
extern int SMES_HideXY[2][2], SMES_HideWH[2], SMES_HideCol[4];
extern int SMES_LineXY[2][2], SMES_LineWH[2], SMES_LineCol[4];
extern int SMES_FontXY[2], SMES_FontWH[2], SMES_FontCol[4];

static __inline__ void smes_set_uv(SMesFontPacket *p, int uv[2][4])
{
    p->gs.uv0.u = uv[0][0] << 4;
    p->gs.uv0.v = uv[0][1] << 4;
    p->gs.uv1.u = uv[1][0] << 4;
    p->gs.uv1.v = uv[1][1] << 4;
}

void SMES_StartMess(void)
{
    int uv[2][4];
    int type, u, v, i, j;
    SMesFontPacket *sprt;

    if (gGameMode & GAME_SCENARIO_CLEARED)
        type = SMES_STAGE_CLEAR;
    else if (gGameMode & GAME_PLAYER_DEAD)
        type = SMES_PLAYER_DEAD;
    else
        type = SMES_GAME_OVER;
    v = SMES_TexUV[type].v;
    u = SMES_TexUV[type].u;
    SMES_Type = type;
    for (i = 0; i < 2; i++) {
        SMesPacket *frame = &SMMesPkt[i];
        for (j = 0; j < 2; j++) {
            sprt = &frame->font[j];
            sprt->gs.tex0 = SMES_Tex0[type][j];
            uv[0][0] = u + j * 256;
            uv[0][1] = v;
            uv[1][1] = v + 64;
            uv[1][0] = u + j * 256 + 256;
            smes_set_uv(sprt, uv);
            sprt->gs.env.clamp.data = GSPRM_CLAMP(2, 2, uv[0][0], uv[1][0] - 1, uv[0][1], uv[1][1] - 1);
        }
    }
    SMES_FontXY[0] = 128;
    SMES_FontWH[0] = 0;
    SMES_FontXY[1] = SMES_Y(176);
    SMES_FontWH[1] = 96;
    SMES_FontCol[0] = 128;
    SMES_FontCol[3] = 0;
    SMES_FontCol[1] = 128;
    SMES_FontCol[2] = 128;
    SMES_LineXY[0][0] = 320;
    SMES_LineWH[0] = 0;
    SMES_LineXY[1][0] = 320;
#if DW2_REGION >= DW2_REGION_EU
    /* Europe sets both line y values (now 255, the colour value) before the colours. */
    SMES_LineXY[0][1] = SMES_Y(223);
    SMES_LineXY[1][1] = SMES_Y(223);
#endif
    SMES_LineCol[0] = 255;
#if DW2_REGION < DW2_REGION_EU
    SMES_LineXY[0][1] = SMES_Y(223);
#endif
    SMES_LineCol[3] = 0;
    SMES_LineWH[1] = 2;
    SMES_LineCol[1] = 255;
    SMES_LineCol[2] = 255;
#if DW2_REGION < DW2_REGION_EU
    SMES_LineXY[1][1] = SMES_Y(223);
#endif
    SMES_HideWH[0] = 0;
    SMES_HideWH[1] = SMES_Y(160);
    SMES_HideXY[1][1] = SMES_Y(288);
    SMES_HideCol[3] = 0;
    SMES_HideXY[0][0] = 0;
    SMES_HideXY[1][0] = 0;
    SMES_HideXY[0][1] = 0;
    SMES_HideCol[0] = 255;
    SMES_HideCol[1] = 255;
    SMES_HideCol[2] = 255;
    SMES_BaseWH[1] = 0;
    SMES_BaseCol[1] = 0;
    SMES_BaseCol[2] = 0;
    SMES_BaseXY[1] = SMES_Y(224);
    SMES_BaseCol[0] = 0;
    SMES_BaseCol[3] = 64;
    SMES_BaseWH[0] = 640;
    SMES_BaseXY[0] = 0;
}
