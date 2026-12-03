/* Data of 025_dispunit.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int gMaxDispUnitGame[8];
static u_int gStageClutTable[10];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int gInitMotTblData[140] __attribute__((aligned(16)));   /* x86-64: init_motion_table.c's DispUnit (the unit's motion frame), 0x230 bytes */
#else
static u_int gInitMotTblData[124];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gModelData[628] __attribute__((aligned(16)));
#else
extern u_int gModelData[312];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gMotionData[192] __attribute__((aligned(16)));
#else
extern u_int gMotionData[96];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gCommonMotion[8] __attribute__((aligned(16)));
#else
extern u_int gCommonMotion[4];
#endif
extern u_int gModelTable[40];
extern u_int gMotionTable[25];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gDData[2] __attribute__((aligned(16)));
#else
extern u_int gDData[1];
#endif
static u_int gMaxDispCnt[1];
static u_char gDispListCnt[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int gDispList[516] __attribute__((aligned(16)));   /* x86-64: declared up to 1536 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char gDispList[1024];
#endif

/* .data 32 B */
static u_int gMaxDispUnitGame[8] = {
#if DW2_PAL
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: the same values at init_motion_table.c's DispUnit offsets (the frame's pointers 8 bytes, its GsCoord 0xa0) */
static u_int gInitMotTblData[140] __attribute__((aligned(16))) = {
    [2] = 0x3f800000, 0x40c90fdb,
    [22] = 0x01ff0000,
    [99] = 0x3f800000, [103] = 0x3f800000, [105] = 0x3f800000, [107] = 0x3f800000,
    [111] = 0xff000000,
    [125] = 0x40c90fdb, [127] = 0x437a0000
};
#else
static u_int gInitMotTblData[124] = {
    0x00000000, 0x00000000, 0x3f800000, 0x40c90fdb,
    [15] = 0x01ff0000,
    [87] = 0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0x3f800000, 0x00000000, 0x3f800000, 0x00000000,
    0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0xff000000,
    [111] = 0x40c90fdb, 0x00000000, 0x437a0000
};
#endif
/* .data 1248 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 1872 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gModelData[628] __attribute__((aligned(16))) = {
    0
};
#else
u_int gModelData[312] = {
    0
};
#endif
/* .data 384 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 768 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gMotionData[192] __attribute__((aligned(16))) = {
    0
};
#else
u_int gMotionData[96] = {
    0
};
#endif
/* .data 16 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gCommonMotion[8] __attribute__((aligned(16))) = {
    0
};
#else
u_int gCommonMotion[4] = {
    0
};
#endif
/* .data 160 B */
u_int gModelTable[40] = {
    0
};
/* .data 100 B */
u_int gMotionTable[25] = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gDData[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int gDData[1] = {
    0
};
#endif
/* .sdata 4 B */
static u_int gMaxDispCnt[1] = {
    0x0000001c
};
/* .sbss 4 B, size from next symbol */
static u_char gDispListCnt[4];
/* .bss 1024 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int gDispList[516] __attribute__((aligned(16)));   /* x86-64: declared up to 1536 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char gDispList[1024];
#endif
