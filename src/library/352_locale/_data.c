/* Data of 352_locale.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int __mb_cur_max[1];
static u_int lc_ctype[2];
static u_int sym_lc_ctype_3[2] __asm__("lc_ctype.3");
static u_int last_lc_ctype[6];
static u_int sym_last_lc_ctype_4[2] __asm__("last_lc_ctype.4");
static const u_int lconv[12];

/* .data 4 B */
u_int __mb_cur_max[1] = {
    0x00000001
};
/* .data 8 B, size from next symbol */
static u_int lc_ctype[2] = {
    0x00000043
};
/* .data 8 B */
static u_int sym_lc_ctype_3[2] __asm__("lc_ctype.3") = {
    0x00000043
};
/* .data 24 B, size from next symbol */
static u_int last_lc_ctype[6] = {
    0x00000043, 0x00000000, 0x49497350, 0x6b62696c,
#if DW2_REGION >= DW2_REGION_EU
    0x6c6e7265, 0x30333531
#else
    0x6c6e7265, 0x30313531
#endif
};
/* .data 8 B */
static u_int sym_last_lc_ctype_4[2] __asm__("last_lc_ctype.4") = {
    0x00000043
};
/* .rodata 48 B */
static const u_int lconv[12] = {
    (u_int)".", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", 0x7f7f7f7f, 0x7f7f7f7f
};
