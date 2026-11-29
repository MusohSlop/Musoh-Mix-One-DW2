/* Data of 080_gameover.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int GOverTexInfo[8];
static u_char GOver_Pkt[448];

/* .data 32 B */
static u_int GOverTexInfo[8] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
#else
    0x00000000, 0xfffffff8, 0x00000000, 0x00000000,
#endif
    0x00000280, 0x000001c0
};
/* .bss 448 B, size from next symbol */
static u_char GOver_Pkt[448];
