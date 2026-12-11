/* Data of 284_sf_scalbn.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static const u_int two25[1];
static const u_int twom25[1];
static const u_int huge[1];
static const u_int tiny[1];

/* .rodata 4 B */
static const u_int two25[1] = {
    0x4c000000
};
/* .rodata 4 B */
static const u_int twom25[1] = {
    0x33000000
};
/* .rodata 4 B */
static const u_int huge[1] = {
    0x7149f2ca
};
/* .rodata 4 B */
static const u_int tiny[1] = {
    0x0da24260
};
#if DW2_REGION == DW2_REGION_FR
/* 0x3e3a80 .rodata 27 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e3a80[] = "tPadDma Structure Invalid\n";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e38b0 .rodata 27 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e38b0[] = "tPadDma Structure Invalid\n";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e22c0 .rodata 27 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e22c0[] = "tPadDma Structure Invalid\n";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3de980 .rodata 27 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de980[] = "tPadDma Structure Invalid\n";
#else
/* 0x3b8490 .rodata 27 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b8490[] = "tPadDma Structure Invalid\n";
#endif
