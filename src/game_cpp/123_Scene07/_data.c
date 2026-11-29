/* Data of 123_Scene07.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int bGrayStart[1];
extern u_int nMaxSoldier[1];

/* .sdata 4 B */
u_int bGrayStart[1] = {
    0
};
/* .sdata 4 B */
u_int nMaxSoldier[1] = {
    0x00000010
};
#if DW2_REGION == DW2_REGION_FR
/* 0x3e7b30 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7b30[5] = "\200\200\200\177";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e7950 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7950[5] = "\200\200\200\177";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e6398 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6398[5] = "\200\200\200\177";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3e29d8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e29d8[5] = "\200\200\200\177";
#else
/* 0x3bc918 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc918[5] = "\200\200\200\177";
#endif
