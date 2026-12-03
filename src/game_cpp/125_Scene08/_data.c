/* Data of 125_Scene08.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif


static u_int _pnHitFrameCut1[12];
static u_int _pnHitSoldierCut1[12];
static u_int _pnHitFrameCut2[3];
static u_int _pnHitSoldierCut2[3];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static void *_pnHitArray[6];
#else
static u_int _pnHitArray[6];
#endif
static u_int _pnHitFrameCut3[2];
static u_int _pnHitSoldierCut3[2];
static u_char _nHitCnt[8];

/* .data 48 B */
static u_int _pnHitFrameCut1[12] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000008, 0x0000000b, 0x0000000d, 0x0000000e,
    0x0000000f, 0x00000010, 0x00000013, 0x00000015,
    0x00000018, 0x00000019, 0x0000001c, 0x00000053
#else
    0x00000009, 0x0000000f, 0x00000010, 0x00000011,
    0x00000013, 0x00000014, 0x00000017, 0x00000019,
    0x0000001d, 0x0000001f, 0x00000022, 0x00000064
#endif
};
/* .data 48 B */
static u_int _pnHitSoldierCut1[12] = {
    0x00000001, 0x00000002, 0x00000003, 0x00000004,
    0x00000005, 0x00000006, 0x00000007, 0x00000008,
    0x00000009, 0x0000000a, 0x0000000b
};
/* .data 12 B */
static u_int _pnHitFrameCut2[3] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000009, 0x00000026, 0x00000071
#else
    0x0000000b, 0x0000002e, 0x00000088
#endif
};
/* .data 12 B */
static u_int _pnHitSoldierCut2[3] = {
    0x00000004, 0x00000001
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .data 24 B */
static void *_pnHitArray[6] = {
    _pnHitFrameCut1, _pnHitFrameCut2, _pnHitFrameCut3, _pnHitSoldierCut1,
    _pnHitSoldierCut2, _pnHitSoldierCut3
};
#else
/* .data 24 B */
static u_int _pnHitArray[6] = {
    (u_int)_pnHitFrameCut1, (u_int)_pnHitFrameCut2, (u_int)_pnHitFrameCut3, (u_int)_pnHitSoldierCut1,
    (u_int)_pnHitSoldierCut2, (u_int)_pnHitSoldierCut3
};
#endif
/* .sdata 8 B */
static u_int _pnHitFrameCut3[2] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000014, 0x00000051
#else
    0x00000018, 0x00000061
#endif
};
/* .sdata 8 B */
static u_int _pnHitSoldierCut3[2] = {
    0x00000003
};
/* .sbss 8 B, size from next symbol */
static u_char _nHitCnt[8];
#if DW2_REGION == DW2_REGION_FR
/* 0x3e7b48 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7b48[5] = "\200\200\200\177";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e7968 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7968[5] = "\200\200\200\177";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e63b0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e63b0[5] = "\200\200\200\177";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3e29f0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e29f0[5] = "\200\200\200\177";
#else
/* 0x3bc930 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc930[5] = "\200\200\200\177";
#endif
