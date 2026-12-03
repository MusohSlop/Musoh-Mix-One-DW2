#include "081_title.h"
#include "069_setprim.h"
#include "region.h"

/* EU (SLES_500.57): the background sprite is stretched over the 512-line PAL screen and the
 * loading glyphs sit 48 lines lower. */
#if DW2_REGION >= DW2_REGION_EU
#define TITLE_LOAD_Y 432
#elif DW2_REGION >= DW2_REGION_US
#define TITLE_LOAD_Y 384
#else
#define TITLE_LOAD_Y 384
#endif

/* SLES_500.58 / SLES_500.59: the loading text has 19 / 17 glyphs (EU 11) at x 304 / 302, 16 / 18 apart (EU 344, 24);
   each glyph is 13 quadwords of the load packet (TITLE_LoadDraw.c). */
#if DW2_REGION == DW2_REGION_FR
#define TITLE_LOAD_GLYPHS 19
#define TITLE_LOAD_X 304
#define TITLE_LOAD_STEP 16
#elif DW2_REGION == DW2_REGION_DE
#define TITLE_LOAD_GLYPHS 17
#define TITLE_LOAD_X 302
#define TITLE_LOAD_STEP 18
#else
#define TITLE_LOAD_GLYPHS 11
#define TITLE_LOAD_X 344
#define TITLE_LOAD_STEP 24
#endif

typedef unsigned long long u64;

typedef GsprmTexInfo TitleTexInfo;

typedef struct TitleBuffData {
    u64 adr;
    int w, h, psm, pad[3];
} TitleBuffData;

/* Each sprite slot has an eight-byte pad after its GS registers. */
typedef struct TitleSprite {
    GsprmSprtPacket gs;
    u64 pad;
} TitleSprite;

typedef struct TitleStartPacket {
    unsigned int vif[4];
    TitleSprite sprite;
} TitleStartPacket;

typedef struct TitleLoadPacket {
    unsigned int vif[4];
    TitleSprite sprites[TITLE_LOAD_GLYPHS];
} TitleLoadPacket;

typedef struct TitleFadePacket {
    unsigned int vif[4];
    GsprmTilePacket tile;
} TitleFadePacket;

extern volatile int gScreenX, gScreenY, gResV_div;
extern int TitleBgColor, TitleStartDisp, TitleStartAlpha, TitleLoadDisp, TitleLoadTimer;
extern int TitleFadeColor, TitleFadeAlpha;
extern TitleTexInfo TitleBgTexInfo, TitleStartTexInfo, TitleFontTexInfo;
extern int TitleLoadCharaData[11];
extern u64 TitleBgTex0, TitleStartTex0, sprt_tex0;
extern TitleStartPacket TitleBgPkt[2];
extern TitleStartPacket TitleStartPkt[2];
extern TitleLoadPacket TitleLoadPkt[2];
extern TitleFadePacket TitleFadePkt[2];
extern u64 TitlePadDataTable[8];
extern TitleBuffData main_gulClutData[];
extern TitleBuffData game_gulTexData[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memset(void *, int, __SIZE_TYPE__);
#else
extern void *memset(void *, int, unsigned int);
#endif
extern void change_gulbufdata(int);
extern void TITLE_ReadData(void);
extern void GSPRM_InitVif1Code(unsigned int *, unsigned int);
extern void GSPRM_InitSprtPacket(GsprmSprtPacket *, u64, GsprmTexInfo *, int);
extern void GSPRM_InitTilePacket(GsprmTilePacket *, int *, int, int *, int *);
extern void CRYSTAL_Init(void *, TitleTexInfo *);

void TITLE_Init(int mode, int flag)
{
    TitleTexInfo tex;
    int col[4];
    u64 tex0;
    int i, j, k;
    int *chara;
    GsprmSprtPacket *spr;
    TitleStartPacket *bg;
    TitleStartPacket *st;
    TitleFadePacket *fade;
    TitleLoadPacket *ld;

    memset(col, 0, 16);
    col[3] = 128;
    change_gulbufdata(1);
    TITLE_ReadData();
    TitleWorldTimer = 0;
    if (flag) {
        TitleBgColor = 96;
        TitleStartDisp = 0;
    } else {
        TitleStartDisp = 1;
        TitleBgColor = 128;
    }
    tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((main_gulClutData[81].adr >> 6) << 37);
    TitleStartAlpha = 128;
    TitleLoadDisp = 0;
    TitleLoadTimer = 0;
    TitleFadeColor = 0;
    TitleFadeAlpha = 128;
    tex.w = 32;
    tex.h = 32;
    tex.filter = 0;
    for (i = 0; i < 2; i++) {
        bg = &TitleBgPkt[i];
        GSPRM_InitVif1Code(bg->vif, 13);
        GSPRM_InitSprtPacket(&bg->sprite.gs, TitleBgTex0, &TitleBgTexInfo, 1);
#if DW2_REGION >= DW2_REGION_EU
        bg->sprite.gs.xyz1.x = (gScreenX + 640) << 4;
        bg->sprite.gs.xyz1.y = (gScreenY + 512 / gResV_div) << 4;
        bg->sprite.gs.xyz1.z = 1;
#endif
        bg->sprite.gs.env.dthe.data = 1;
        st = &TitleStartPkt[i];
        GSPRM_InitVif1Code(st->vif, 13);
        GSPRM_InitSprtPacket(&st->sprite.gs, TitleStartTex0, &TitleStartTexInfo, 0x8000);
        ld = &TitleLoadPkt[i];
        st->sprite.gs.env.alpha.data = 0x8000000044ULL;
        GSPRM_InitVif1Code(ld->vif, TITLE_LOAD_GLYPHS * 13);
        for (j = 0; j < TITLE_LOAD_GLYPHS; j++) {
            spr = &ld->sprites[j].gs;
            tex.x = TITLE_LOAD_X + j * TITLE_LOAD_STEP;
            tex.y = TITLE_LOAD_Y;
            tex.u = (TitleLoadCharaData[j] % 8) * 32;
            tex.v = (TitleLoadCharaData[j] / 8) * 32;
            GSPRM_InitSprtPacket(spr, tex0, &tex, 0x8000);
            {
                int sx = gScreenX + TITLE_LOAD_STEP;
                spr->xyz1.x = (sx + (unsigned short)tex.x) << 4;
            }
            spr->xyz1.y = (gScreenY + (tex.y + 24) / gResV_div) << 4;
            spr->xyz1.z = 0x8000;
            spr->env.alpha.data = 0x8000000044ULL;
        }
        fade = &TitleFadePkt[i];
        GSPRM_InitVif1Code(fade->vif, 11);
        GSPRM_InitTilePacket(&fade->tile, &TitleBgTexInfo.x, 0xffff, &TitleBgTexInfo.w, col);
#if DW2_REGION >= DW2_REGION_EU
        fade->tile.xyz[1].x = (gScreenX + 640) << 4;
        fade->tile.xyz[1].y = (gScreenY + 512 / gResV_div) << 4;
        fade->tile.xyz[1].z = 0xffff;
#endif
        fade->tile.env.alpha.data = 0x8000000044ULL;
    }
    TitleCrystalDisp = TITLE_CRYSTAL_OFF;
    for (i = 0; i < 3; i++) {
        TitleCrystalOnOff[i] = 0;
    }
    if (mode == TITLE_MAIN_OPTIONS) {
        TitleCrystalTimer = 0;
        TitleCrystalSelect = 2;
    } else if (mode == TITLE_MAIN_FREE_PLAY) {
        TitleCrystalSelect = 1;
        TitleCrystalTimer = 0;
    } else {
        TitleCrystalSelect = 0;
        TitleCrystalTimer = 0;
    }
    TitleCrystalRot[0] = 0.0f;
    TitleCrystalRot[3] = 1.0f;
    TitleCrystalRot[2] = 0.0f;
    TitleCrystalRot[1] = 0.0f;
    for (i = 0; i < 3; i++) {
        TitleCrystalPos[i][0] = 0.0f;
        TitleCrystalPos[i][1] = 0.0f;
        TitleCrystalPos[i][2] = 0.0f;
        TitleCrystalPos[i][3] = 1.0f;
        TitleCrystalCol[i][0] = 160.0f;
        TitleCrystalCol[i][1] = 200.0f;
        TitleCrystalCol[i][2] = 208.0f;
        TitleCrystalCol[i][3] = 255.0f;
    }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    CRYSTAL_Init((void *)(__INTPTR_TYPE__)(game_gulTexData[3].adr >> 6), &TitleFontTexInfo);
#else
    CRYSTAL_Init((void *)(int)(game_gulTexData[3].adr >> 6), &TitleFontTexInfo);
#endif
    for (k = 7; k >= 0; k--) {
        TitlePadDataTable[k] = 0;
    }
}
