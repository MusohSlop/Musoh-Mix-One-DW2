/* Data of 029_effect.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
#if DW2_REGION == DW2_REGION_FR
 *   SHEET_TAG+0xc: pointer to static group_buff of 017_minimap.c (+0x14ed2)
#elif DW2_REGION == DW2_REGION_DE
 *   SHEET_TAG+0xc: pointer to static group_buff of 017_minimap.c (+0x150d2)
#elif DW2_REGION >= DW2_REGION_EU
 *   SHEET_TAG+0xc: pointer to static group_buff of 017_minimap.c (+0x16652)
#elif DW2_REGION >= DW2_REGION_US
 *   SHEET_TAG+0xc: pointer to static player_buff of 017_minimap.c (+0x62)
#else
 *   SHEET_TAG+0xc: pointer to static kc of 044_kanji.c (+0xb5a2)
#endif
 */


extern u_int REGSET_TAG[4];
extern u_int REGSET_TAG_EOP[4];
extern u_int SHEET_TAG[4];
extern u_int aREGSET_TAG[4];
static u_int sym_minv_337[4] __asm__("minv.337");
static u_int sym_maxv_338[4] __asm__("maxv.338");
extern u_int EffDimxReg[12];
extern u_int EffDimxRegD[12];
extern u_int RetDimxReg[12];
extern u_int TestReg[12];
extern u_int TestRegNoAlpha[12];
extern u_int DtheRegON[12];
extern u_int DtheRegOFF[12];
extern u_int Tex1RegOn[12];
extern u_int Tex1RegOff[12];
extern u_int ClampRegOff[12];
extern u_int WaitVU[12];
extern u_int EndOfPacket[12];
extern u_int SheetAlphaADD1[24];
extern u_int SheetAlphaADD2[24];
extern u_int SheetAlphaSUB[24];
extern u_int SheetAlphaOff[24];
extern u_int FIRE1_TEX[2];
extern u_int SMOKE1_TEX[2];
extern u_int HIT_TEX[2];
extern u_int CHARGE_TEX[2];
extern u_int PART_RED[2];
extern u_int PART_BLU[2];
extern u_int PART_GRA[2];
extern u_int PART_GRE[2];
extern u_int PART_YEL[2];
extern u_int GURD_TEX[2];
extern u_int HAJI_TEX[2];
extern u_int RAMWA_Y_TEX[2];
extern u_int RAMWA_B_TEX[2];
extern u_int RAMWA_R_TEX[2];
extern u_int RAMWA_G_TEX[2];
extern u_int RAMWA_P_TEX[2];
extern u_int RAMWA_C_TEX[2];
extern u_int RAMPIKA_TEX[2];
extern u_int ZERI_TEX[2];
extern u_int SIBUKI_TEX[2];
extern u_int PIYO_TEX[2];
extern u_int SNOW_TEX[2];
extern u_int SUN_TEX[2];
extern u_int FLARE_TEX[2];
extern u_int HEI_TEX[2];
extern u_int STAR01_TEX[2];
extern u_int EF02_TEX[2];

/* .data 16 B */
u_int REGSET_TAG[4] = {
    0x00000001, 0x10000000, 0x0000000e
};
/* .data 16 B */
u_int REGSET_TAG_EOP[4] = {
    0x00008001, 0x10000000, 0x0000000e
};
/* .data 16 B */
u_int SHEET_TAG[4] = {
    0x00000000, 0xe4000000, 0xc12c1270, 0x00412412
};
/* .data 16 B */
u_int aREGSET_TAG[4] = {
    0x00000004, 0x10000000, 0x0000000e
};
/* minv.207 (.data, 16 B): function-local static, defined by its function source */
/* maxv.208 (.data, 16 B): function-local static, defined by its function source */
/* minv.212 (.data, 16 B): function-local static, defined by its function source */
/* maxv.213 (.data, 16 B): function-local static, defined by its function source */
/* .data 16 B */
static u_int sym_minv_337[4] __asm__("minv.337") = {
#if DW2_REGION >= DW2_REGION_EU
    0x44d80000, 0x44f00000, 0x00000000, 0x42800000
#else
    0x44d80000, 0x44f20000, 0x00000000, 0x42800000
#endif
};
/* .data 16 B */
static u_int sym_maxv_338[4] __asm__("maxv.338") = {
#if DW2_REGION >= DW2_REGION_EU
    0x45140000, 0x45080000, 0x00000000, 0x463b8000
#else
    0x45140000, 0x45070000, 0x00000000, 0x463b8000
#endif
};
/* .data 48 B */
u_int EffDimxReg[12] = {
    0
};
/* .data 48 B */
u_int EffDimxRegD[12] = {
    0
};
/* .data 48 B */
u_int RetDimxReg[12] = {
    0
};
/* .data 48 B */
u_int TestReg[12] = {
    0
};
/* .data 48 B */
u_int TestRegNoAlpha[12] = {
    0
};
/* .data 48 B */
u_int DtheRegON[12] = {
    0
};
/* .data 48 B */
u_int DtheRegOFF[12] = {
    0
};
/* .data 48 B */
u_int Tex1RegOn[12] = {
    0
};
/* .data 48 B */
u_int Tex1RegOff[12] = {
    0
};
/* .data 48 B */
u_int ClampRegOff[12] = {
    0
};
/* .data 48 B */
u_int WaitVU[12] = {
    0
};
/* .data 48 B */
u_int EndOfPacket[12] = {
    0
};
/* .data 96 B */
u_int SheetAlphaADD1[24] = {
    0
};
/* .data 96 B */
u_int SheetAlphaADD2[24] = {
    0
};
/* .data 96 B */
u_int SheetAlphaSUB[24] = {
    0
};
/* .data 96 B */
u_int SheetAlphaOff[24] = {
    0
};
/* .sdata 8 B */
u_int FIRE1_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int SMOKE1_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int HIT_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int CHARGE_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int PART_RED[2] = {
    0
};
/* .sdata 8 B */
u_int PART_BLU[2] = {
    0
};
/* .sdata 8 B */
u_int PART_GRA[2] = {
    0
};
/* .sdata 8 B */
u_int PART_GRE[2] = {
    0
};
/* .sdata 8 B */
u_int PART_YEL[2] = {
    0
};
/* .sdata 8 B */
u_int GURD_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int HAJI_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int RAMWA_Y_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int RAMWA_B_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int RAMWA_R_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int RAMWA_G_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int RAMWA_P_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int RAMWA_C_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int RAMPIKA_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int ZERI_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int SIBUKI_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int PIYO_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int SNOW_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int SUN_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int FLARE_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int HEI_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int STAR01_TEX[2] = {
    0
};
/* .sdata 8 B */
u_int EF02_TEX[2] = {
    0
};
