/* Data of 125_Scene08.cpp (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _pnHitFrameCut1[12];
static u_int _pnHitSoldierCut1[12];
static u_int _pnHitFrameCut2[3];
static u_int _pnHitSoldierCut2[3];
static u_int _pnHitArray[6];
static u_int _pnHitFrameCut3[2];
static u_int _pnHitSoldierCut3[2];
static u_char _nHitCnt[8];

/* .data 48 B */
static u_int _pnHitFrameCut1[12] = {
    0x00000009, 0x0000000f, 0x00000010, 0x00000011,
    0x00000013, 0x00000014, 0x00000017, 0x00000019,
    0x0000001d, 0x0000001f, 0x00000022, 0x00000064
};
/* .data 48 B */
static u_int _pnHitSoldierCut1[12] = {
    0x00000001, 0x00000002, 0x00000003, 0x00000004,
    0x00000005, 0x00000006, 0x00000007, 0x00000008,
    0x00000009, 0x0000000a, 0x0000000b
};
/* .data 12 B */
static u_int _pnHitFrameCut2[3] = {
    0x0000000b, 0x0000002e, 0x00000088
};
/* .data 12 B */
static u_int _pnHitSoldierCut2[3] = {
    0x00000004, 0x00000001
};
/* .data 24 B */
static u_int _pnHitArray[6] = {
    (u_int)_pnHitFrameCut1, (u_int)_pnHitFrameCut2, (u_int)_pnHitFrameCut3, (u_int)_pnHitSoldierCut1,
    (u_int)_pnHitSoldierCut2, (u_int)_pnHitSoldierCut3
};
/* .sdata 8 B */
static u_int _pnHitFrameCut3[2] = {
    0x00000018, 0x00000061
};
/* .sdata 8 B */
static u_int _pnHitSoldierCut3[2] = {
    0x00000003
};
/* .sbss 8 B, size from next symbol */
static u_char _nHitCnt[8];
#if DW2_REGION >= DW2_REGION_US
/* 0x3e29f0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e29f0[5] = "\200\200\200\177";
#else
/* 0x3bc930 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc930[5] = "\200\200\200\177";
#endif
