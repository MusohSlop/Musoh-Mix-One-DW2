/* Data of 009_gsfunc.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

#if DW2_REGION >= DW2_REGION_US
extern u_char CheckInvolve[];
#else
extern u_char check_chara_coregion[];
#endif

static u_int gAtkDataHorse[8];
static u_int gAtkDataHorse2[8];
static u_int gAtkDataInvolve[8];

/* .data 32 B */
static u_int gAtkDataHorse[8] = {
    0x00000000, 0x00008000, 0xff001400, 0x00000000,
#if DW2_REGION >= DW2_REGION_US
    (u_int)CheckInvolve + 0x5fc, 0x0b000000
#else
    (u_int)check_chara_coregion + 0xec, 0x0b000000
#endif
};
/* .data 32 B */
static u_int gAtkDataHorse2[8] = {
    0x00000000, 0x00008100, 0xff000000, 0x00000000,
    0x00110028, 0x0b000000
};
/* .data 32 B */
static u_int gAtkDataInvolve[8] = {
    0x00000000, 0x00008100, 0xff000000, 0x00000000,
    0x00110028, 0x0b000000
};
