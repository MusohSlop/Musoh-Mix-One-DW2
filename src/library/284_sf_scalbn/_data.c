/* Data of 284_sf_scalbn.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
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
#if DW2_REGION >= DW2_REGION_US
/* 0x3de980 .rodata 27 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de980[] = "tPadDma Structure Invalid\n";
#else
/* 0x3b8490 .rodata 27 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b8490[] = "tPadDma Structure Invalid\n";
#endif
