/* Data of 120_Scene06.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _nTigerScaleNum[1];
static u_int _vFadeColor[1];

/* .sdata 4 B */
static u_int _nTigerScaleNum[1] = {
    0
};
/* .sdata 4 B */
static u_int _vFadeColor[1] = {
    0x80000000
};
#if DW2_REGION == DW2_REGION_FR
/* 0x3e7b18 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7b18[1] = { 0x7f808080 };
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e7938 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7938[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e6380 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e6380[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_US
/* 0x3e29c0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e29c0[1] = { 0x7f808080 };
#else
/* 0x3bc900 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3bc900[1] = { 0x7f808080 };
#endif
