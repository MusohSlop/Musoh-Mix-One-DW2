/* Data of 077_stgtitle.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int StgTLFontTexInfo[16];
static u_int StgTLBgTexInfo[8];
static u_char STGTL_BgTex0[8];
static u_char STGTL_FontTex0[16];
static u_char StgTL_Pkt[1280];

/* .data 64 B */
static u_int StgTLFontTexInfo[16] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000040, 0x000000a0, 0x00000000, 0x00000040,
#else
    0x00000040, 0x00000080, 0x00000000, 0x00000040,
#endif
    0x00000200, 0x00000080, 0x00000000, 0x00000001,
#if DW2_REGION >= DW2_REGION_EU
    0x00000040, 0x00000120, 0x00000000, 0x000000c0,
#else
    0x00000040, 0x00000100, 0x00000000, 0x000000c0,
#endif
    0x00000200, 0x00000040, 0x00000000, 0x00000001
};
/* .data 32 B */
static u_int StgTLBgTexInfo[8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000100, 0x00000100, 0x00000000, 0x00000001
};
/* .sbss 8 B, size from next symbol */
static u_char STGTL_BgTex0[8];
/* .bss 16 B, size from next symbol */
static u_char STGTL_FontTex0[16];
/* .bss 1280 B, size from next symbol */
static u_char StgTL_Pkt[1280];
