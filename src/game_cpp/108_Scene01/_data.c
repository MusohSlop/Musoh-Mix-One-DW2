/* Data of 108_Scene01.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int nMotionStop[1];

/* .sdata 4 B */
static u_int nMotionStop[1] = {
    0
};
#if DW2_REGION == DW2_REGION_FR
/* 0x3e7ac8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7ac8[5] = "\200\200\200\177";
/* 0x3e7ad0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7ad0[5] = "\200\200\200\177";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e78e8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e78e8[5] = "\200\200\200\177";
/* 0x3e78f0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e78f0[5] = "\200\200\200\177";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e6330 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6330[5] = "\200\200\200\177";
/* 0x3e6338 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6338[5] = "\200\200\200\177";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3e2970 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2970[5] = "\200\200\200\177";
/* 0x3e2978 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2978[5] = "\200\200\200\177";
#else
/* 0x3bc8b0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc8b0[5] = "\200\200\200\177";
/* 0x3bc8b8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc8b8[5] = "\200\200\200\177";
#endif
