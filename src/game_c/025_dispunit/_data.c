/* Data of 025_dispunit.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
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

/* 0x354190 .data 32 B */
static u_int gMaxDispUnitGame[8] = {
    0x00000018, 0x00000018, 0x00000018, 0x00000018,
    0x00000018, 0x00000018, 0x00000018, 0x00000018
};
/* 0x3541b0 .data 40 B */
static u_int gStageClutTable[10] = {
    0x03020100, 0x02010004, 0x00000403, 0x00010000,
    0x00000100, 0x00000100, 0x00010000, 0x00000000,
    0x00000001, 0x00000100
};
/* 0x3541e0 .data 496 B */
static u_int gInitMotTblData[124] = {
    0x00000000, 0x00000000, 0x3f800000, 0x40c90fdb,
    [15] = 0x01ff0000,
    [87] = 0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0x3f800000, 0x00000000, 0x3f800000, 0x00000000,
    0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0xff000000,
    [111] = 0x40c90fdb, 0x00000000, 0x437a0000
};
/* 0x3543d0 .data 1248 B */
u_int gModelData[312] = {
    0
};
/* 0x3548b0 .data 384 B */
u_int gMotionData[96] = {
    0
};
/* 0x354a30 .data 16 B */
u_int gCommonMotion[4] = {
    0
};
/* 0x354a40 .data 160 B */
u_int gModelTable[40] = {
    0
};
/* 0x354ae0 .data 100 B */
u_int gMotionTable[25] = {
    0
};
/* 0x3bb7f8 .sdata 4 B */
u_int gDData[1] = {
    0
};
/* 0x3bb7fc .sdata 4 B */
static u_int gMaxDispCnt[1] = {
    0x0000001c
};
/* 0x3bcdbc .sbss 4 B, size from next symbol */
static u_char gDispListCnt[4];
/* 0x4030b0 .bss 1024 B, size from next symbol */
static u_char gDispList[1024];
