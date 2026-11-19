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
typedef struct { int x, y; } SMesPoint;
typedef struct { int width, height; } SMesSize;
typedef struct { int red, green, blue, alpha; } SMesColor;

extern SMesPoint SMES_BaseXY, SMES_HideXY[2], SMES_LineXY[2], SMES_FontXY;
extern SMesSize SMES_BaseWH, SMES_HideWH, SMES_LineWH, SMES_FontWH;
extern SMesColor SMES_BaseCol, SMES_HideCol, SMES_LineCol, SMES_FontCol;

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
    SMES_Type = type;
    v = SMES_TexUV[type].v;
    u = SMES_TexUV[type].u;
    for (i = 0; i < 2; i++) {
        SMesPacket *frame = &SMMesPkt[i];
        const u_long64 *texture = SMES_Tex0[type];
        for (j = 0; j < 2; j++, texture++) {
            sprt = &frame->font[j];
            uv[1][1] = v + 64;
            uv[0][0] = u + j * 256;
            uv[1][0] = u + j * 256 + 256;
            sprt->gs.tex0 = *texture;
            uv[0][1] = v;
            smes_set_uv(sprt, uv);
            sprt->gs.env.clamp.data = GSPRM_CLAMP(2, 2, uv[0][0], uv[1][0] - 1, uv[0][1], uv[1][1] - 1);
        }
    }
    /* Initialize the paired sprites and tiles before the opening animation. */
    SMES_FontCol.red = 128;
    SMES_LineXY[0].x = 320;
    SMES_FontXY.y = 176;
    SMES_LineCol.red = 255;
    SMES_FontWH.height = 96;
    SMES_HideCol.green = 255;
    SMES_LineXY[1].y = 223;
    SMES_BaseCol.alpha = 64;
    SMES_LineWH.height = 2;
    SMES_FontXY.x = 128;
    SMES_HideWH.height = 160;
    SMES_HideXY[1].y = 288;
    SMES_LineWH.width = 0;
    SMES_LineCol.blue = 255;
    SMES_HideXY[0].y = 0;
    SMES_BaseCol.red = 0;
    SMES_BaseXY.y = 224;
    SMES_BaseWH.width = 640;
    SMES_HideXY[0].x = 0;
    SMES_HideCol.red = 255;
    SMES_LineXY[1].x = 320;
    SMES_HideXY[1].x = 0;
    SMES_FontWH.width = 0;
    SMES_FontCol.blue = 128;
    SMES_FontCol.alpha = 0;
    SMES_FontCol.green = 128;
    SMES_LineCol.green = 255;
    SMES_LineXY[0].y = 223;
    SMES_HideWH.width = 0;
    SMES_HideCol.alpha = 0;
    SMES_LineCol.alpha = 0;
    SMES_HideCol.blue = 255;
    SMES_BaseCol.blue = 0;
    SMES_BaseWH.height = 0;
    SMES_BaseXY.x = 0;
    SMES_BaseCol.green = 0;
}
