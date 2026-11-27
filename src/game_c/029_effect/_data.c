/* Data of 029_effect.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   SHEET_TAG+0xc: pointer to static kc of 044_kanji.c (+0xb5a2)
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

/* 0x354c80 .data 16 B */
u_int REGSET_TAG[4] = {
    0x00000001, 0x10000000, 0x0000000e
};
/* 0x354c90 .data 16 B */
u_int REGSET_TAG_EOP[4] = {
    0x00008001, 0x10000000, 0x0000000e
};
/* 0x354ca0 .data 16 B */
u_int SHEET_TAG[4] = {
    0x00000000, 0xe4000000, 0xc12c1270, 0x00412412
};
/* 0x354cb0 .data 16 B */
u_int aREGSET_TAG[4] = {
    0x00000004, 0x10000000, 0x0000000e
};
/* minv.207 (.data, 16 B at 0x354cc0): function-local static, defined by its function source */
/* maxv.208 (.data, 16 B at 0x354cd0): function-local static, defined by its function source */
/* minv.212 (.data, 16 B at 0x354ce0): function-local static, defined by its function source */
/* maxv.213 (.data, 16 B at 0x354cf0): function-local static, defined by its function source */
/* 0x354d00 .data 16 B */
static u_int sym_minv_337[4] __asm__("minv.337") = {
    0x44d80000, 0x44f20000, 0x00000000, 0x42800000
};
/* 0x354d10 .data 16 B */
static u_int sym_maxv_338[4] __asm__("maxv.338") = {
    0x45140000, 0x45070000, 0x00000000, 0x463b8000
};
/* 0x354d20 .data 48 B */
u_int EffDimxReg[12] = {
    0
};
/* 0x354d50 .data 48 B */
u_int EffDimxRegD[12] = {
    0
};
/* 0x354d80 .data 48 B */
u_int RetDimxReg[12] = {
    0
};
/* 0x354db0 .data 48 B */
u_int TestReg[12] = {
    0
};
/* 0x354de0 .data 48 B */
u_int TestRegNoAlpha[12] = {
    0
};
/* 0x354e10 .data 48 B */
u_int DtheRegON[12] = {
    0
};
/* 0x354e40 .data 48 B */
u_int DtheRegOFF[12] = {
    0
};
/* 0x354e70 .data 48 B */
u_int Tex1RegOn[12] = {
    0
};
/* 0x354ea0 .data 48 B */
u_int Tex1RegOff[12] = {
    0
};
/* 0x354ed0 .data 48 B */
u_int ClampRegOff[12] = {
    0
};
/* 0x354f00 .data 48 B */
u_int WaitVU[12] = {
    0
};
/* 0x354f30 .data 48 B */
u_int EndOfPacket[12] = {
    0
};
/* 0x354f60 .data 96 B */
u_int SheetAlphaADD1[24] = {
    0
};
/* 0x354fc0 .data 96 B */
u_int SheetAlphaADD2[24] = {
    0
};
/* 0x355020 .data 96 B */
u_int SheetAlphaSUB[24] = {
    0
};
/* 0x355080 .data 96 B */
u_int SheetAlphaOff[24] = {
    0
};
/* 0x3bb800 .sdata 8 B */
u_int FIRE1_TEX[2] = {
    0
};
/* 0x3bb808 .sdata 8 B */
u_int SMOKE1_TEX[2] = {
    0
};
/* 0x3bb810 .sdata 8 B */
u_int HIT_TEX[2] = {
    0
};
/* 0x3bb818 .sdata 8 B */
u_int CHARGE_TEX[2] = {
    0
};
/* 0x3bb820 .sdata 8 B */
u_int PART_RED[2] = {
    0
};
/* 0x3bb828 .sdata 8 B */
u_int PART_BLU[2] = {
    0
};
/* 0x3bb830 .sdata 8 B */
u_int PART_GRA[2] = {
    0
};
/* 0x3bb838 .sdata 8 B */
u_int PART_GRE[2] = {
    0
};
/* 0x3bb840 .sdata 8 B */
u_int PART_YEL[2] = {
    0
};
/* 0x3bb848 .sdata 8 B */
u_int GURD_TEX[2] = {
    0
};
/* 0x3bb850 .sdata 8 B */
u_int HAJI_TEX[2] = {
    0
};
/* 0x3bb858 .sdata 8 B */
u_int RAMWA_Y_TEX[2] = {
    0
};
/* 0x3bb860 .sdata 8 B */
u_int RAMWA_B_TEX[2] = {
    0
};
/* 0x3bb868 .sdata 8 B */
u_int RAMWA_R_TEX[2] = {
    0
};
/* 0x3bb870 .sdata 8 B */
u_int RAMWA_G_TEX[2] = {
    0
};
/* 0x3bb878 .sdata 8 B */
u_int RAMWA_P_TEX[2] = {
    0
};
/* 0x3bb880 .sdata 8 B */
u_int RAMWA_C_TEX[2] = {
    0
};
/* 0x3bb888 .sdata 8 B */
u_int RAMPIKA_TEX[2] = {
    0
};
/* 0x3bb890 .sdata 8 B */
u_int ZERI_TEX[2] = {
    0
};
/* 0x3bb898 .sdata 8 B */
u_int SIBUKI_TEX[2] = {
    0
};
/* 0x3bb8a0 .sdata 8 B */
u_int PIYO_TEX[2] = {
    0
};
/* 0x3bb8a8 .sdata 8 B */
u_int SNOW_TEX[2] = {
    0
};
/* 0x3bb8b0 .sdata 8 B */
u_int SUN_TEX[2] = {
    0
};
/* 0x3bb8b8 .sdata 8 B */
u_int FLARE_TEX[2] = {
    0
};
/* 0x3bb8c0 .sdata 8 B */
u_int HEI_TEX[2] = {
    0
};
/* 0x3bb8c8 .sdata 8 B */
u_int STAR01_TEX[2] = {
    0
};
/* 0x3bb8d0 .sdata 8 B */
u_int EF02_TEX[2] = {
    0
};
