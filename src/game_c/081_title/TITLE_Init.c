#include "081_title.h"

typedef unsigned long long u64;

typedef struct TitleTexInfo {
    int x, y, u, v, w, h, palette, other;
} TitleTexInfo;

typedef struct TitleBuffData {
    u64 adr;
    int w, h, psm, pad[3];
} TitleBuffData;

/* Sprite packet body (0xd0 bytes), as gagedisp.c / stgtitle.c. */
typedef struct TitleSprt {
    char pad[48];
    u64 alpha;                  /* 0x30 */
    char pad38[0xc0 - 0x38];
    unsigned short x1, y1;      /* 0xc0 */
    int z1;                     /* 0xc4 */
    char padc8[8];
} TitleSprt;

typedef struct TitleBgPacket {
    char vif[16];
    char spr[112];
    u64 test;                   /* 0x80 */
    char tail[224 - 0x88];
} TitleBgPacket;

typedef struct TitleStartPacket {
    char vif[16];
    TitleSprt spr;
} TitleStartPacket;

typedef struct TitleLoadPacket {
    char vif[16];
    TitleSprt spr[11];
} TitleLoadPacket;

typedef struct TitleFadePacket {
    char vif[16];
    char tile[48];
    u64 alpha;                  /* 0x40 */
    char tail[192 - 0x48];
} TitleFadePacket;

extern volatile int gScreenX, gScreenY, gResV_div;
extern int TitleBgColor, TitleStartDisp, TitleStartAlpha, TitleLoadDisp, TitleLoadTimer;
extern int TitleFadeColor, TitleFadeAlpha;
extern TitleTexInfo TitleBgTexInfo, TitleStartTexInfo, TitleFontTexInfo;
extern int TitleLoadCharaData[11];
extern u64 TitleBgTex0, TitleStartTex0, sprt_tex0;
extern TitleBgPacket TitleBgPkt[2];
extern TitleStartPacket TitleStartPkt[2];
extern TitleLoadPacket TitleLoadPkt[2];
extern TitleFadePacket TitleFadePkt[2];
extern u64 TitlePadDataTable[8];
extern TitleBuffData main_gulClutData[];
extern TitleBuffData game_gulTexData[];
extern void *memset(void *, int, unsigned int);
extern void change_gulbufdata(int);
extern void TITLE_ReadData(void);
extern void GSPRM_InitVif1Code(void *, int);
extern void GSPRM_InitSprtPacket(void *, u64, void *, int);
extern void GSPRM_InitTilePacket(void *, void *, int, void *, int *);
extern void CRYSTAL_Init(int, TitleTexInfo *);

void TITLE_Init(int mode, int flag)
{
    TitleTexInfo tex;
    int col[4];
    u64 tex0, alpha;
    int i, j, k;
    int *chara;
    TitleSprt *spr;
    TitleBgPacket *bg;
    TitleStartPacket *st;
    TitleFadePacket *fade;
    TitleLoadPacket *ld;
    TitleTexInfo *bginfo;

    memset(col, 0, 16);
    col[3] = 128;
    change_gulbufdata(1);
    TITLE_ReadData();
    TitleWorldTimer = 0;
    if (flag) {
        TitleStartDisp = 0;
        TitleBgColor = 96;
    } else {
        TitleBgColor = 128;
        TitleStartDisp = 1;
    }
    tex0 = (sprt_tex0 & 0xfff8001fffffffffULL) | ((main_gulClutData[81].adr >> 6) << 37);
    TitleFadeAlpha = 128;
    tex.h = 32;
    TitleStartAlpha = 128;
    bginfo = &TitleBgTexInfo;
    TitleLoadDisp = 0;
    TitleLoadTimer = 0;
    TitleFadeColor = 0;
    alpha = 0x8000000044ULL;
    tex.w = 32;
    tex.other = 0;
    for (i = 0; i < 2; i++) {
        bg = &TitleBgPkt[i];
        GSPRM_InitVif1Code(bg, 13);
        GSPRM_InitSprtPacket(bg->spr, TitleBgTex0, &TitleBgTexInfo, 1);
        bg->test = 1;
        st = &TitleStartPkt[i];
        GSPRM_InitVif1Code(st, 13);
        GSPRM_InitSprtPacket(&st->spr, TitleStartTex0, &TitleStartTexInfo, 0x8000);
        st->spr.alpha = alpha;
        ld = &TitleLoadPkt[i];
        GSPRM_InitVif1Code(ld, 143);
        spr = ld->spr;
        chara = TitleLoadCharaData;
        for (j = 0; j < 11; j++, spr++) {
            tex.x = 344 + j * 24;
            tex.y = 384;
            tex.u = (*chara % 8) * 32;
            tex.v = (*chara / 8) * 32;
            chara++;
            GSPRM_InitSprtPacket(spr, tex0, &tex, 0x8000);
            spr->x1 = (gScreenX + 24 + (unsigned short)tex.x) << 4;
            spr->y1 = (gScreenY + (tex.y + 24) / gResV_div) << 4;
            spr->z1 = 0x8000;
            spr->alpha = alpha;
        }
        fade = &TitleFadePkt[i];
        GSPRM_InitVif1Code(fade, 11);
        GSPRM_InitTilePacket(fade->tile, bginfo, 0xffff, &bginfo->w, col);
        fade->alpha = alpha;
    }
    TitleCrystalDisp = 2;
    for (i = 2; i >= 0; i--) {
        TitleCrystalOnOff[i] = 0;
    }
    if (mode == 7) {
        TitleCrystalTimer = 0;
        TitleCrystalSelect = 2;
    } else if (mode == 6) {
        TitleCrystalTimer = 0;
        TitleCrystalSelect = 1;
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
    CRYSTAL_Init(game_gulTexData[3].adr >> 6, &TitleFontTexInfo);
    for (k = 7; k >= 0; k--) {
        TitlePadDataTable[k] = 0;
    }
}
