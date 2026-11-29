/* Data of 074_stopmess.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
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

/* .data 64 B */
static u_int SMES_ForceExchageTable[16] = {
    0x00000000, 0x00000001, 0x00000002, 0x00000003,
    0x00000004, 0x00000005, 0x00000006, 0x00000004,
    0x00000007, 0x00000004, 0x00000007, 0x00000004,
    0x00000007, 0x00000006, 0x00000006, 0x00000004
};
/* .data 32 B */
static u_int SMES_TexUV[8] = {
    0x00000000, 0x00000040, 0x00000000, 0x00000080,
    0x00000000, 0x000000c0, 0x00000040
};
/* .data 64 B */
static u_int SMesStgTexInfo[16] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000180, 0x00000192, 0x00000040, 0x00000000,
#else
    0x00000180, 0x00000160, 0x00000040, 0x00000000,
#endif
    0x000000e0, 0x00000040, 0x00000006, 0x00000001,
#if DW2_REGION >= DW2_REGION_EU
    0x00000180, 0x00000192, 0x00000120, 0x00000000,
#else
    0x00000180, 0x00000160, 0x00000120, 0x00000000,
#endif
    0x000000e0, 0x00000040, 0x00000007, 0x00000001
};
/* .data 64 B */
static u_int SMesFontTexInfo[16] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000040,
    0x00000100, 0x00000040, 0x00000000, 0x00000001,
    0x00000000, 0x00000000, 0x00000100, 0x00000040,
    0x00000100, 0x00000040, 0x00000001, 0x00000001
};
/* .data 16 B */
static u_int SMES_FontCol[4] = {
    0x00000080, 0x00000080, 0x00000080
};
/* .data 16 B */
static u_int SMES_BaseCol[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000040
};
/* .data 16 B */
static u_int SMES_HideXY[4] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000000, 0x00000000, 0x00000000, 0x00000120
#else
    0x00000000, 0x00000000, 0x00000000, 0x00000140
#endif
};
/* .data 16 B */
static u_int SMES_HideCol[4] = {
    0x000000ff, 0x000000ff, 0x000000ff
};
/* .data 16 B */
static u_int SMES_LineXY[4] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000000, 0x000000c0, 0x00000000, 0x0000013e
#else
    0x00000000, 0x000000a0, 0x00000000, 0x0000011e
#endif
};
/* .data 16 B */
static u_int SMES_LineCol[4] = {
    0x000000ff, 0x000000ff, 0x000000ff, 0x00000080
};
/* .sdata 4 B */
static u_int SMES_StgTime[1] = {
    0
};
/* .sdata 8 B */
static u_int SMES_FontXY[2] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000080, 0x000000d0
#else
    0x00000080, 0x000000b0
#endif
};
/* .sdata 8 B */
static u_int SMES_FontWH[2] = {
    0x00000180, 0x00000060
};
/* .sdata 8 B */
static u_int SMES_BaseXY[2] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000000, 0x000000c0
#else
    0x00000000, 0x000000a0
#endif
};
/* .sdata 8 B */
static u_int SMES_BaseWH[2] = {
    0x00000280, 0x00000080
};
/* .sdata 8 B */
static u_int SMES_HideWH[2] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000280, 0x000000c0
#else
    0x00000280, 0x000000a0
#endif
};
/* .sdata 8 B */
static u_int SMES_LineWH[2] = {
    0x00000280, 0x00000002
};
/* .sdata 4 B */
static u_int SMES_Type[1] = {
    0
};
/* .sdata 4 B */
static u_int SMES_Action[1] = {
    0
};
/* .sdata 4 B */
static u_int SMES_Timer[1] = {
    0
};
/* .bss 64 B, size from next symbol */
static u_char SMES_Tex0[64];
/* .bss 1216 B, size from next symbol */
static u_char SMStgPkt[1216];
/* .bss 2624 B, size from next symbol */
static u_char SMMesPkt[2624];
