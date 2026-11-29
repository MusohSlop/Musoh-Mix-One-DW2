/* Data of 115_Scene04.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _nWeaponHitFrame[18];
static u_int _nHitSoldierID[18];
extern u_int S04_SOLDIER_NUM[1];
static u_char _nHitCnt[4];

/* .data 72 B */
static u_int _nWeaponHitFrame[18] = {
    0x0000000b, 0x00000025, 0x00000035, 0x0000005d,
    0x00000060, 0x000000ad, 0x000000d7, 0x000000ec,
    0x000000fc, 0x00000004, 0x00000016, 0x0000002b,
    0x00000067, 0x0000007b, 0x000000a6, 0x000000b6,
    0x000000de, 0x000000f5
};
/* .data 72 B */
static u_int _nHitSoldierID[18] = {
    0x00000000, 0x00000001, 0x00000002, 0x00000003,
    0x00000006, 0x00000005, 0x00000007, 0x00000009,
    0x00000008, 0x00000000, 0x00000001, 0x00000002,
    0x00000005, 0x00000003, 0x00000006, 0x00000007,
    0x00000009, 0x00000008
};
/* .sdata 4 B */
u_int S04_SOLDIER_NUM[1] = {
    0x0000000a
};
/* .sbss 4 B, size from next symbol */
static u_char _nHitCnt[4];
#if DW2_REGION == DW2_REGION_FR
/* 0x3e7b00 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7b00[5] = "\200\200\200\177";
/* 0x3e7b08 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7b08[1] = { 0x7f808080 };
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e7920 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7920[5] = "\200\200\200\177";
/* 0x3e7928 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7928[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e6368 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6368[5] = "\200\200\200\177";
/* 0x3e6370 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e6370[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_US
/* 0x3e29a8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e29a8[5] = "\200\200\200\177";
/* 0x3e29b0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e29b0[1] = { 0x7f808080 };
#else
/* 0x3bc8e8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc8e8[5] = "\200\200\200\177";
/* 0x3bc8f0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3bc8f0[1] = { 0x7f808080 };
#endif
