/* Data of 038_mainsprt.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


#if DW2_REGION >= DW2_REGION_EU
extern u_int KanjiTex0[2];
#endif
extern u_int sprt_tex0[2];

#if DW2_REGION >= DW2_REGION_EU
/* .sdata 8 B */
u_int KanjiTex0[2] = {
    0
};
#endif
/* .sdata 8 B */
u_int sprt_tex0[2] = {
    0
};
