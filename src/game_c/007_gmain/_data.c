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
extern u_int gPlayerData[12];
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
u_int gPlayerData[12] = {
    0
};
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
