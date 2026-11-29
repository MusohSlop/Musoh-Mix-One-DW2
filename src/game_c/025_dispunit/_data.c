/* Data of 025_dispunit.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int gMaxDispUnitGame[8];
static u_int gStageClutTable[10];
static u_int gInitMotTblData[124];
extern u_int gModelData[312];
extern u_int gMotionData[96];
extern u_int gCommonMotion[4];
extern u_int gModelTable[40];
extern u_int gMotionTable[25];
extern u_int gDData[1];
static u_int gMaxDispCnt[1];
static u_char gDispListCnt[4];
static u_char gDispList[1024];

/* .data 32 B */
static u_int gMaxDispUnitGame[8] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000018, 0x00000018, 0x00000018, 0x00000018,
    0x00000018, 0x00000018, 0x00000018, 0x00000018
#elif DW2_REGION >= DW2_REGION_US
    0x00000014, 0x00000014, 0x00000014, 0x00000014,
    0x00000014, 0x00000014, 0x00000014, 0x00000014
#else
    0x00000018, 0x00000018, 0x00000018, 0x00000018,
    0x00000018, 0x00000018, 0x00000018, 0x00000018
#endif
};
/* .data 40 B */
static u_int gStageClutTable[10] = {
    0x03020100, 0x02010004, 0x00000403, 0x00010000,
    0x00000100, 0x00000100, 0x00010000, 0x00000000,
    0x00000001, 0x00000100
};
/* .data 496 B */
static u_int gInitMotTblData[124] = {
    0x00000000, 0x00000000, 0x3f800000, 0x40c90fdb,
    [15] = 0x01ff0000,
    [87] = 0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0x3f800000, 0x00000000, 0x3f800000, 0x00000000,
    0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0xff000000,
    [111] = 0x40c90fdb, 0x00000000, 0x437a0000
};
/* .data 1248 B */
u_int gModelData[312] = {
    0
};
/* .data 384 B */
u_int gMotionData[96] = {
    0
};
/* .data 16 B */
u_int gCommonMotion[4] = {
    0
};
/* .data 160 B */
u_int gModelTable[40] = {
    0
};
/* .data 100 B */
u_int gMotionTable[25] = {
    0
};
/* .sdata 4 B */
u_int gDData[1] = {
    0
};
/* .sdata 4 B */
static u_int gMaxDispCnt[1] = {
    0x0000001c
};
/* .sbss 4 B, size from next symbol */
static u_char gDispListCnt[4];
/* .bss 1024 B, size from next symbol */
static u_char gDispList[1024];
