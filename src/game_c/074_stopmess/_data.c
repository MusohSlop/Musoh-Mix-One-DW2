/* Data of 074_stopmess.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int SMES_ForceExchageTable[16];
static u_int SMES_TexUV[8];
static u_int SMesStgTexInfo[16];
static u_int SMesFontTexInfo[16];
static u_int SMES_FontCol[4];
static u_int SMES_BaseCol[4];
static u_int SMES_HideXY[4];
static u_int SMES_HideCol[4];
static u_int SMES_LineXY[4];
static u_int SMES_LineCol[4];
static u_int SMES_StgTime[1];
static u_int SMES_FontXY[2];
static u_int SMES_FontWH[2];
static u_int SMES_BaseXY[2];
static u_int SMES_BaseWH[2];
static u_int SMES_HideWH[2];
static u_int SMES_LineWH[2];
static u_int SMES_Type[1];
static u_int SMES_Action[1];
static u_int SMES_Timer[1];
static u_char SMES_Tex0[64];
static u_char SMStgPkt[1216];
static u_char SMMesPkt[2624];

/* 0x383c50 .data 64 B */
static u_int SMES_ForceExchageTable[16] = {
    0x00000000, 0x00000001, 0x00000002, 0x00000003,
    0x00000004, 0x00000005, 0x00000006, 0x00000004,
    0x00000007, 0x00000004, 0x00000007, 0x00000004,
    0x00000007, 0x00000006, 0x00000006, 0x00000004
};
/* 0x383c90 .data 32 B */
static u_int SMES_TexUV[8] = {
    0x00000000, 0x00000040, 0x00000000, 0x00000080,
    0x00000000, 0x000000c0, 0x00000040
};
/* 0x383cb0 .data 64 B */
static u_int SMesStgTexInfo[16] = {
    0x00000180, 0x00000160, 0x00000040, 0x00000000,
    0x000000e0, 0x00000040, 0x00000006, 0x00000001,
    0x00000180, 0x00000160, 0x00000120, 0x00000000,
    0x000000e0, 0x00000040, 0x00000007, 0x00000001
};
/* 0x383cf0 .data 64 B */
static u_int SMesFontTexInfo[16] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000040,
    0x00000100, 0x00000040, 0x00000000, 0x00000001,
    0x00000000, 0x00000000, 0x00000100, 0x00000040,
    0x00000100, 0x00000040, 0x00000001, 0x00000001
};
/* 0x383d30 .data 16 B */
static u_int SMES_FontCol[4] = {
    0x00000080, 0x00000080, 0x00000080
};
/* 0x383d40 .data 16 B */
static u_int SMES_BaseCol[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000040
};
/* 0x383d50 .data 16 B */
static u_int SMES_HideXY[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000140
};
/* 0x383d60 .data 16 B */
static u_int SMES_HideCol[4] = {
    0x000000ff, 0x000000ff, 0x000000ff
};
/* 0x383d70 .data 16 B */
static u_int SMES_LineXY[4] = {
    0x00000000, 0x000000a0, 0x00000000, 0x0000011e
};
/* 0x383d80 .data 16 B */
static u_int SMES_LineCol[4] = {
    0x000000ff, 0x000000ff, 0x000000ff, 0x00000080
};
/* 0x3bc768 .sdata 4 B */
static u_int SMES_StgTime[1] = {
    0
};
/* 0x3bc770 .sdata 8 B */
static u_int SMES_FontXY[2] = {
    0x00000080, 0x000000b0
};
/* 0x3bc778 .sdata 8 B */
static u_int SMES_FontWH[2] = {
    0x00000180, 0x00000060
};
/* 0x3bc780 .sdata 8 B */
static u_int SMES_BaseXY[2] = {
    0x00000000, 0x000000a0
};
/* 0x3bc788 .sdata 8 B */
static u_int SMES_BaseWH[2] = {
    0x00000280, 0x00000080
};
/* 0x3bc790 .sdata 8 B */
static u_int SMES_HideWH[2] = {
    0x00000280, 0x000000a0
};
/* 0x3bc798 .sdata 8 B */
static u_int SMES_LineWH[2] = {
    0x00000280, 0x00000002
};
/* 0x3bc7a0 .sdata 4 B */
static u_int SMES_Type[1] = {
    0
};
/* 0x3bc7a4 .sdata 4 B */
static u_int SMES_Action[1] = {
    0
};
/* 0x3bc7a8 .sdata 4 B */
static u_int SMES_Timer[1] = {
    0
};
/* 0x4640f0 .bss 64 B, size from next symbol */
static u_char SMES_Tex0[64];
/* 0x464130 .bss 1216 B, size from next symbol */
static u_char SMStgPkt[1216];
/* 0x4645f0 .bss 2624 B, size from next symbol */
static u_char SMMesPkt[2624];
