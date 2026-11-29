/* Data of 072_mainknj.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int MKNJ_NameTexInfo[8];
static u_int MKNJ_NameColor[48];
static u_int MKNJ_NamePoint[4];
static u_int MKNJ_HPTexInfo[32];
static u_int MKNJ_NameDisp[1];
static u_char MKNJ_Tex[1024];
#if DW2_REGION == DW2_REGION_FR
static u_char MKNJ_NamePkt[187264];
#elif DW2_REGION == DW2_REGION_DE
static u_char MKNJ_NamePkt[193536];
#elif DW2_REGION >= DW2_REGION_US
static u_char MKNJ_NamePkt[149632];
#else
static u_char MKNJ_NamePkt[61824];
#endif

/* .data 32 B */
static u_int MKNJ_NameTexInfo[8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
#if DW2_REGION >= DW2_REGION_US
    0x00000010, 0x0000001c, 0x00000000, 0x00000001
#else
    0x00000018, 0x00000018, 0x00000000, 0x00000001
#endif
};
/* .data 192 B */
static u_int MKNJ_NameColor[48] = {
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000020, 0x00000080, 0x00000080, 0x00000080,
    0x00000020, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x000000ff, 0x00000000, 0x00000000, 0x00000080,
    0x000000ff, 0x00000000, 0x00000000, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080,
    0x00000080, 0x00000080, 0x00000080, 0x00000080
};
/* .data 16 B */
static u_int MKNJ_NamePoint[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x3f800000
};
/* .data 128 B */
static u_int MKNJ_HPTexInfo[32] = {
#if DW2_REGION >= DW2_REGION_US
    0x00000000, 0x00000000, 0x000001d0, 0x00000038,
#else
    0x00000000, 0x00000000, 0x000001a8, 0x00000080,
#endif
    0x00000004, 0x00000006, 0x00000030, 0x00000000,
#if DW2_REGION >= DW2_REGION_US
    0x00000000, 0x00000000, 0x000001d4, 0x00000038,
#else
    0x00000000, 0x00000000, 0x000001ac, 0x00000080,
#endif
    0x00000004, 0x00000006, 0x00000030, 0x00000000,
#if DW2_REGION >= DW2_REGION_US
    0x00000000, 0x00000000, 0x000001d8, 0x00000038,
#else
    0x00000000, 0x00000000, 0x000001b0, 0x00000080,
#endif
    0x00000001, 0x00000006, 0x00000030, 0x00000000,
#if DW2_REGION >= DW2_REGION_US
    0x00000000, 0x00000000, 0x000001c8, 0x00000070,
#else
    0x00000000, 0x00000000, 0x000001b8, 0x00000038,
#endif
    0x00000001, 0x00000006, 0x00000031
};
/* .sdata 4 B */
static u_int MKNJ_NameDisp[1] = {
    0
};
/* .bss 1024 B, size from next symbol */
static u_char MKNJ_Tex[1024];
#if DW2_REGION == DW2_REGION_FR
/* .bss 187264 B, size from next symbol */
static u_char MKNJ_NamePkt[187264];
#elif DW2_REGION == DW2_REGION_DE
/* .bss 193536 B, size from next symbol */
static u_char MKNJ_NamePkt[193536];
#elif DW2_REGION >= DW2_REGION_US
/* .bss 149632 B, size from next symbol */
static u_char MKNJ_NamePkt[149632];
#else
/* .bss 61824 B, size from next symbol */
static u_char MKNJ_NamePkt[61824];
#endif
