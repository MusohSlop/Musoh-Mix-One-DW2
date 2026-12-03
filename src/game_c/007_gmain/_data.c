/* Data of 007_gmain.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


#if DW2_REGION >= DW2_REGION_US
extern u_int gBGM_Num[16];
#else
static u_int gBGM_Num[16];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gPlayerData[28] __attribute__((aligned(16)));
#else
extern u_int gPlayerData[12];
#endif
extern u_int gGameMode[1];
extern u_int gGameModeSet[1];
extern u_int gGameModeClear[1];

/* .data 64 B */
#if DW2_REGION >= DW2_REGION_US
u_int gBGM_Num[16] = {
#else
static u_int gBGM_Num[16] = {
#endif
    0x00000000, 0x00000000, 0x00000001, 0x00000001,
    0x00000002, 0x00000002, 0x00000003, 0x00000003,
    0x00000005, 0x00000004, 0x00000006, 0x00000006,
    0x00000007, 0x00000008, 0x0000000a, 0x00000009
};
/* .data 48 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 64 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gPlayerData[28] __attribute__((aligned(16))) = {
    0
};
#else
u_int gPlayerData[12] = {
    0
};
#endif
/* .sdata 4 B */
u_int gGameMode[1] = {
    0
};
/* .sdata 4 B */
u_int gGameModeSet[1] = {
    0
};
/* .sdata 4 B */
u_int gGameModeClear[1] = {
    0
};
