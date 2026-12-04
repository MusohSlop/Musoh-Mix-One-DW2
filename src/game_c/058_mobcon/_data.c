/* Data of 058_mobcon.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif

extern u_char MobjNoAct[];
extern u_char SetAppearance[];
extern u_char SetBridge[];
extern u_char SetBrokenMobj[];
extern u_char SetConnectedMobj[];
extern u_char SetDisappearance[];
extern u_char SetFallenMobjPre[];
extern u_char SetFallenMobj[];
extern u_char SetMovingPre[];
extern u_char SetMoving[];
extern u_char SetRevolvingDoorCC[];
extern u_char SetRevolvingDoorCW[];
extern u_char SetSlidingDoorH[];
extern u_char SetSlidingDoorV[];
extern u_char SetUpDownMobj[];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static void *MoveMobjAct[12];
#else
static u_int MoveMobjAct[12];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static void *MoveMobjPreAct[12];
#else
static u_int MoveMobjPreAct[12];
#endif
static u_int fragRockAc[20];
static u_int fragRockOffset[20];
static u_int fragRockRot[20];
static u_int fragBoxAc[64];
static u_int fragBoxRot[64];
static u_int fragBoxOffset[64];
static u_int fragPotAc[32];
static u_int fragPotOffset[32];
static u_int fragPotRot[32];
extern u_int nullVector[4];
extern u_int shipSpeed[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int pMovingMobj[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_int pMovingMobj[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pMobjHead[2] __attribute__((aligned(16)));
#else
extern u_int pMobjHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pMobjTail[2] __attribute__((aligned(16)));
#else
extern u_int pMobjTail[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pBobjHead[2] __attribute__((aligned(16)));
#else
extern u_int pBobjHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pBobjTail[2] __attribute__((aligned(16)));
#else
extern u_int pBobjTail[1];
#endif
static u_char eventTable[8];
static u_char eventInitFlag[4];
static u_char fragRockTable[1];
static u_char fragPotTable[1];
static u_char fragBoxTable[2];
static u_char fragRockTableState[8];
static u_char fragPotTableState[8];
static u_char fragBoxTableState[8];
static u_char rockSeTable[16];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .data 48 B */
static void *MoveMobjAct[12] = {
    SetRevolvingDoorCW, SetRevolvingDoorCC, SetSlidingDoorH, SetSlidingDoorV,
    SetBridge, SetFallenMobj, SetUpDownMobj, SetBrokenMobj,
    SetConnectedMobj, SetAppearance, SetDisappearance, SetMoving
};
#else
/* .data 48 B */
static u_int MoveMobjAct[12] = {
    (u_int)SetRevolvingDoorCW, (u_int)SetRevolvingDoorCC, (u_int)SetSlidingDoorH, (u_int)SetSlidingDoorV,
    (u_int)SetBridge, (u_int)SetFallenMobj, (u_int)SetUpDownMobj, (u_int)SetBrokenMobj,
    (u_int)SetConnectedMobj, (u_int)SetAppearance, (u_int)SetDisappearance, (u_int)SetMoving
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .data 48 B */
static void *MoveMobjPreAct[12] = {
    MobjNoAct, MobjNoAct, MobjNoAct, MobjNoAct,
    MobjNoAct, SetFallenMobjPre, MobjNoAct, MobjNoAct,
    MobjNoAct, MobjNoAct, MobjNoAct, SetMovingPre
};
#else
/* .data 48 B */
static u_int MoveMobjPreAct[12] = {
    (u_int)MobjNoAct, (u_int)MobjNoAct, (u_int)MobjNoAct, (u_int)MobjNoAct,
    (u_int)MobjNoAct, (u_int)SetFallenMobjPre, (u_int)MobjNoAct, (u_int)MobjNoAct,
    (u_int)MobjNoAct, (u_int)MobjNoAct, (u_int)MobjNoAct, (u_int)SetMovingPre
};
#endif
/* .data 80 B */
static u_int fragRockAc[20] = {
    0x40933333, 0xc1200000, 0x400ccccd, 0x00000000,
    0x40f33333, 0xc1200000, 0x40800000, 0x00000000,
    0xc0866666, 0xc1200000, 0xc0333333, 0x00000000,
    0xc0f9999a, 0xc1200000, 0x40333333, 0x00000000,
    0x400ccccd, 0xc1200000, 0x40e00000
};
/* .data 80 B */
static u_int fragRockOffset[20] = {
    0x41bc0000, 0x41a4cccd, 0x41333333, 0x3f800000,
    0x421a0000, 0x4114cccd, 0x41a00000, 0x3f800000,
    0xc1a80000, 0x4039999a, 0xc1666666, 0x3f800000,
    0xc21e0000, 0x3fa66666, 0x4169999a, 0x3f800000,
    0x413ccccd, 0xc0d00000, 0x420c0000, 0x3f800000
};
/* .data 80 B */
static u_int fragRockRot[20] = {
#if DW2_PAL
    0xbd80adfd, 0x00000000, 0x3e0d8c30, 0x00000000,
    0xbe00adfd, 0x00000000, 0x3e747dc7, 0x00000000,
    0x3db426c8, 0x00000000, 0xbe00adfd, 0x00000000,
    0xbdb426c8, 0x00000000, 0xbe747dc7, 0x00000000,
    0xbe5ac162, 0x00000000, 0x3d80adfd
#else
    0xbd56774f, 0x00000000, 0x3debe9a4, 0x00000000,
    0xbdd6774f, 0x00000000, 0x3e4bbe24, 0x00000000,
    0x3d962051, 0x00000000, 0xbdd6774f, 0x00000000,
    0xbd962051, 0x00000000, 0xbe4bbe24, 0x00000000,
    0xbe364bd0, 0x00000000, 0x3d56774f
#endif
};
/* .data 256 B */
static u_int fragBoxAc[64] = {
    0x00000000, 0xc11b3333, 0xbff33333, 0x00000000,
    0x3e99999a, 0xc0b33333, 0xc0200000, 0x00000000,
    0x3fb33333, 0xc0666666, 0xc0133333, 0x00000000,
    0xbf99999a, 0xc09ccccd, 0xc0200000, 0x00000000,
    0xc0000000, 0xc0accccd, 0x40000000, 0x00000000,
    0xc0200000, 0xc02ccccd, 0xbe99999a, 0x00000000,
    0xc0133333, 0xc0accccd, 0xc0066666, 0x00000000,
    0x40200000, 0xc0cccccd, 0x3f800000, 0x00000000,
    0x40200000, 0xc02ccccd, 0x00000000, 0x00000000,
    0x40133333, 0xc0f66666, 0xbf000000, 0x00000000,
    0x3dcccccd, 0xc09ccccd, 0x40200000, 0x00000000,
    0x00000000, 0xbf000000, 0x40200000, 0x00000000,
    0x3ff33333, 0xc09ccccd, 0x4019999a, 0x00000000,
    0xbecccccd, 0xc1200000, 0x00000000, 0x00000000,
    0xc0133333, 0xc119999a, 0x00000000, 0x00000000,
    0x00000000, 0xc11b3333, 0x3fc00000
};
/* .data 256 B */
static u_int fragBoxRot[64] = {
#if DW2_PAL
    0x3dcde32f, 0x00000000, 0x00000000, 0x00000000,
    0x3e1a6a63, 0x00000000, 0x00000000, 0x00000000,
    0x3e1a6a63, 0x00000000, 0x3db426c8, 0x00000000,
    0x3e1a6a63, 0x00000000, 0xbd9a6a63, 0x00000000,
    0xbe00adfd, 0x00000000, 0xbe00adfd, 0x00000000,
    0x00000000, 0x00000000, 0xbe1a6a63, 0x00000000,
    0x3e00adfd, 0x00000000, 0xbe0d8c30, 0x00000000,
    0xbd80adfd, 0x00000000, 0x3de79f94, 0x00000000,
    0x00000000, 0x00000000, 0x3e1a6a63, 0x00000000,
    0x00000000, 0x00000000, 0x3e0d8c30, 0x00000000,
    0xbe1a6a63, 0x00000000, 0x00000000, 0x00000000,
    0xbe1a6a63, 0x00000000, 0x00000000, 0x00000000,
    0xbe1a6a63, 0x00000000, 0x3de79f94, 0x00000000,
#else
    0x3dab92a6, 0x00000000, 0x00000000, 0x00000000,
    0x3e00adfd, 0x00000000, 0x00000000, 0x00000000,
    0x3e00adfd, 0x00000000, 0x3d962051, 0x00000000,
    0x3e00adfd, 0x00000000, 0xbd80adfd, 0x00000000,
    0xbdd6774f, 0x00000000, 0xbdd6774f, 0x00000000,
    0x00000000, 0x00000000, 0xbe00adfd, 0x00000000,
    0x3dd6774f, 0x00000000, 0xbdebe9a4, 0x00000000,
    0xbd56774f, 0x00000000, 0x3dc104fa, 0x00000000,
    0x00000000, 0x00000000, 0x3e00adfd, 0x00000000,
    0x00000000, 0x00000000, 0x3debe9a4, 0x00000000,
    0xbe00adfd, 0x00000000, 0x00000000, 0x00000000,
    0xbe00adfd, 0x00000000, 0x00000000, 0x00000000,
    0xbe00adfd, 0x00000000, 0x3dc104fa, 0x00000000,
#endif
    0x80000000, 0x00000000, 0x80000000, 0x00000000,
#if DW2_PAL
    0x80000000, 0x00000000, 0xbe0d8c30, 0x00000000,
    0xbdb426c8
#else
    0x80000000, 0x00000000, 0xbdebe9a4, 0x00000000,
    0xbd962051
#endif
};
/* .data 256 B */
static u_int fragBoxOffset[64] = {
    0xbf800000, 0xc2c20000, 0xc218cccd, 0x3f800000,
    0x40d66666, 0xc2626666, 0xc2480000, 0x3f800000,
    0x41eccccd, 0xc2106666, 0xc23d3333, 0x3f800000,
    0xc1cc0000, 0xc2440000, 0xc2480000, 0x3f800000,
    0xc2266666, 0xc25acccd, 0x42213333, 0x3f800000,
    0xc2480000, 0xc1d9999a, 0xc0cccccd, 0x3f800000,
    0xc23d3333, 0xc258cccd, 0xc2286666, 0x3f800000,
    0x42480000, 0xc280999a, 0x41a40000, 0x3f800000,
    0x42480000, 0xc1df3333, 0x3fd9999a, 0x3f800000,
    0x423e6666, 0xc29a6666, 0xc1266666, 0x3f800000,
    0x40133333, 0xc2440000, 0x42480000, 0x3f800000,
    0xbf800000, 0xc0a00000, 0x42480000, 0x3f800000,
    0x421a0000, 0xc2466666, 0x4240cccd, 0x3f800000,
    0xc1033333, 0xc2c80000, 0x00000000, 0x3f800000,
    0xc23acccd, 0xc2c00000, 0x00000000, 0x3f800000,
    0xbecccccd, 0xc2c33333, 0x41f4cccd, 0x3f800000
};
/* .data 128 B */
static u_int fragPotAc[32] = {
    0xc0000000, 0xc0a00000, 0xbf800000, 0x00000000,
    0xbf800000, 0xc1000000, 0xc0400000, 0x00000000,
    0x3f800000, 0xc0400000, 0xc0400000, 0x00000000,
    0x40000000, 0xc1100000, 0xbf800000, 0x00000000,
    0x40400000, 0xc0000000, 0x3f000000, 0x00000000,
    0x3f800000, 0xc0c00000, 0x40400000, 0x00000000,
    0xc0200000, 0xc1000000, 0x40000000, 0x00000000,
    0xbf000000, 0xc0400000, 0x40200000
};
/* .data 128 B */
static u_int fragPotOffset[32] = {
    0xc1f00000, 0xc2340000, 0xc12ccccd, 0x3f800000,
    0xc14b3333, 0xc2a76666, 0xc1cf3333, 0x3f800000,
    0x410ccccd, 0xc1f33333, 0xc1e0cccd, 0x3f800000,
    0x41d4cccd, 0xc2b53333, 0xc09ccccd, 0x3f800000,
    0x41b9999a, 0xc18c0000, 0x4039999a, 0x3f800000,
    0x41e26666, 0xc2746666, 0x40d9999a, 0x3f800000,
    0xc181999a, 0xc29e999a, 0x41ae6666, 0x3f800000,
    0xc0c00000, 0xc1d0cccd, 0x41accccd, 0x3f800000
};
/* .data 128 B */
static u_int fragPotRot[32] = {
#if DW2_PAL
    0x3e00adfd, 0x00000000, 0xbe00adfd, 0x00000000,
    0x3e4104fc, 0x00000000, 0xbe00adfd, 0x00000000,
    0x3e4104fc, 0x00000000, 0x3e00adfd, 0x00000000,
    0x3e00adfd, 0x00000000, 0x3e00adfd, 0x00000000,
    0xbd80adfd, 0x00000000, 0x3e80adfd, 0x00000000,
    0xbe4104fc, 0x00000000, 0x3e00adfd, 0x00000000,
    0xbe00adfd, 0x00000000, 0xbe00adfd, 0x00000000,
    0xbe00adfd, 0x00000000, 0xbd80adfd
#else
    0x3dd6774f, 0x00000000, 0xbdd6774f, 0x00000000,
    0x3e20d97b, 0x00000000, 0xbdd6774f, 0x00000000,
    0x3e20d97b, 0x00000000, 0x3dd6774f, 0x00000000,
    0x3dd6774f, 0x00000000, 0x3dd6774f, 0x00000000,
    0xbd56774f, 0x00000000, 0x3e56774f, 0x00000000,
    0xbe20d97b, 0x00000000, 0x3dd6774f, 0x00000000,
    0xbdd6774f, 0x00000000, 0xbdd6774f, 0x00000000,
    0xbdd6774f, 0x00000000, 0xbd56774f
#endif
};
/* .data 16 B */
u_int nullVector[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x3f800000
};
/* .sdata 4 B */
u_int shipSpeed[1] = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
static u_int pMovingMobj[2] __attribute__((aligned(16))) = {
    0
};
#else
static u_int pMovingMobj[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pMobjHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pMobjHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pMobjTail[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pMobjTail[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pBobjHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pBobjHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pBobjTail[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pBobjTail[1] = {
    0
};
#endif
/* .sbss 8 B, size from next symbol */
static u_char eventTable[8];
/* .sbss 4 B, size from next symbol */
static u_char eventInitFlag[4];
/* .sbss 1 B, size from next symbol */
static u_char fragRockTable[1];
/* .sbss 1 B, size from next symbol */
static u_char fragPotTable[1];
/* .sbss 2 B, size from next symbol */
static u_char fragBoxTable[2];
/* .sbss 8 B, size from next symbol */
static u_char fragRockTableState[8];
/* .sbss 8 B, size from next symbol */
static u_char fragPotTableState[8];
/* .sbss 8 B, size from next symbol */
static u_char fragBoxTableState[8];
/* .bss 16 B, size from next symbol */
static u_char rockSeTable[16];
