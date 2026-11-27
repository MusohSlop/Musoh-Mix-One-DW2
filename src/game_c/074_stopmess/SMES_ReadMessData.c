#include "region.h"
#if DW2_REGION == DW2_REGION_FR
#define SMES_SEC_CHARA 0xeedc
#define SMES_SEC_FORCE1 0xeff4
#define SMES_SEC_FORCE2 0xf04e
#elif DW2_REGION == DW2_REGION_DE
#define SMES_SEC_CHARA 0xedf4
#define SMES_SEC_FORCE1 0xef0c
#define SMES_SEC_FORCE2 0xef66
#elif DW2_REGION >= DW2_REGION_EU
#define SMES_SEC_CHARA 0xdfb0
#define SMES_SEC_FORCE1 0xe0c8
#define SMES_SEC_FORCE2 0xe122
#elif DW2_REGION >= DW2_REGION_US
#define SMES_SEC_CHARA 0xe747
#define SMES_SEC_FORCE1 0xe85f
#define SMES_SEC_FORCE2 0xe8b9
#else
#define SMES_SEC_CHARA 0xe833
#define SMES_SEC_FORCE1 0xe94b
#define SMES_SEC_FORCE2 0xe9a5
#endif
/* stopmess.c: SMES_ReadMessData */
typedef unsigned long long u64;

typedef struct MainData {
    unsigned char pad0[0x3e90];
    unsigned char character;    /* 0x3e90 */
    unsigned char stage;        /* 0x3e91 */
    unsigned char pad3e92[6];
    int side;                   /* 0x3e98 */
} MainData;

typedef struct TexData {
    unsigned char pad0[0x620];
    u64 clut;                   /* 0x620 */
} TexData;

extern MainData maindata;
extern TexData game_gulTexData;
extern int SMES_ForceExchageTable[][2];
extern u64 SMES_Tex0[6];
extern int *sec_read(int sector, int size);
extern u64 load_tim(int *data, int cbp, int x, int psm, int flag, int count);
extern u64 load_color_to_adr(int *data, u64 adr, u64 tex0, int *work);
extern void free(void *);

void SMES_ReadMessData(void)
{
    int work[4];
    int force, sector, i;
    int side = maindata.side;
    int stage = maindata.stage;
    int character=maindata.character;
    int *data;

    force = SMES_ForceExchageTable[stage][side];
    if (character == 15) {
        if (force == 7)
            force = 8;
    }
    for (i = 0; i < 2; i++) {
        data = sec_read((character * 2 + i) * 5 + SMES_SEC_CHARA, 5);
        SMES_Tex0[i] = load_tim(data, (i << 8) & 0xff00, 64, 49, 0, 1);
        SMES_Tex0[i] = load_color_to_adr(data, game_gulTexData.clut + (i << 6), SMES_Tex0[i], work);
        free(data);
    }
    for (i = 0; i < 2; i++) {
        data = sec_read((force * 2 + i) * 5 + SMES_SEC_FORCE1, 5);
        SMES_Tex0[2 + i] = load_tim(data, (i << 8) & 0xff00, 128, 49, 0, 1);
        SMES_Tex0[2 + i] = load_color_to_adr(data, game_gulTexData.clut + (128 + (i << 6)), SMES_Tex0[2 + i], work);
        free(data);
    }
    for (i = 0; i < 2; i++) {
        data = sec_read((force * 2 + i) * 5 + SMES_SEC_FORCE2, 5);
        SMES_Tex0[4 + i] = load_tim(data, (i << 8) & 0xff00, 192, 49, 0, 1);
        SMES_Tex0[4 + i] = load_color_to_adr(data, game_gulTexData.clut + (256 + (i << 6)), SMES_Tex0[4 + i], work);
        free(data);
    }
}
