/* Data of 028_attack.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

#if DW2_REGION >= DW2_REGION_US
extern u_char FreeResultModel[];
#else
extern u_char set_disp_model[];
#endif

static u_int gAtkDataFallen[8];

/* .data 32 B */
static u_int gAtkDataFallen[8] = {
    0x00000000, 0x00008100, 0xff000000, 0x00000000,
#if DW2_REGION >= DW2_REGION_US
    (u_int)FreeResultModel + 0xd, 0x0b000023
#else
    (u_int)set_disp_model + 0x355, 0x0b000023
#endif
};
