/* Data of 081_title.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif

extern u_char force_can_play_char[];
extern u_char force_can_play_gi_char[];
extern u_char force_can_play_go_char[];
extern u_char force_can_play_shoku_char[];
extern u_char force_can_play_stage[];
extern u_char force_can_select_force[];
extern u_char force_can_use_op_edit[];
extern u_char force_can_use_sound[];

static u_int TitleBgTexInfo[8];
static u_int TitleStartTexInfo[8];
#if DW2_REGION == DW2_REGION_FR
static u_int TitleLoadCharaData[19];
#elif DW2_REGION == DW2_REGION_DE
static u_int TitleLoadCharaData[17];
#else
static u_int TitleLoadCharaData[11];
#endif
static u_int TitleFontTexInfo[8];
static u_int TitleCrystalDefRot[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static void *TitleUrawazaSetFunc[8];
#else
static u_int TitleUrawazaSetFunc[8];
#endif
static const u_int TitleUrawazaPad[128];
static u_int TitleBgColor[1];
static u_int TitleStartDisp[1];
static u_int TitleStartAlpha[1];
static u_int TitleLoadDisp[1];
static u_int TitleLoadTimer[1];
static u_int TitleFadeColor[1];
static u_int TitleFadeAlpha[1];
static u_int TitleCrystalDisp[1];
static u_int TitleCrystalSelect[1];
static u_int TitleCrystalTimer[1];
extern u_int TitleModeTex0[2];
extern u_int TitleContTex0[2];
extern u_int TitleBaseTex0[2];
#if DW2_REGION >= DW2_REGION_US
extern u_int TitleCont2Tex0[2];
#endif
static u_char TitleBgTex0[8];
static u_char TitleStartTex0[8];
static u_char TitleWorldTimer[4];
static u_char TitleBgPkt[448];
static u_char TitleStartPkt[448];
#if DW2_REGION == DW2_REGION_FR
static u_char TitleLoadPkt[7936];
#elif DW2_REGION == DW2_REGION_DE
static u_char TitleLoadPkt[7104];
#else
static u_char TitleLoadPkt[4608];
#endif
static u_char TitleFadePkt[384];
static u_char TitleCrystalOnOff[16];
static u_char TitleCrystalRot[16];
static u_char TitleCrystalPos[48];
static u_char TitleCrystalCol[48];
static u_char TitlePadDataTable[64];

/* .data 32 B */
static u_int TitleBgTexInfo[8] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
#else
    0x00000000, 0xfffffff8, 0x00000000, 0x00000000,
#endif
    0x00000280, 0x000001c0
};
/* .data 32 B */
static u_int TitleStartTexInfo[8] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000040, 0x00000168, 0x00000000, 0x00000000,
    0x00000200, 0x00000040
#else
    0x000000c0, 0x00000140, 0x00000000, 0x00000000,
    0x00000100, 0x00000030
#endif
};
#if DW2_REGION == DW2_REGION_FR
/* .data 76 B */
static u_int TitleLoadCharaData[19] = {
    0x0000000d, 0x00000012, 0x0000000b, 0x0000001c,
    0x00000011, 0x0000000f, 0x00000017, 0x0000000f,
    0x00000018, 0x0000001e, 0x0000000a, 0x0000000f,
    0x00000018, 0x0000000a, 0x0000000d, 0x00000019,
    0x0000001f, 0x0000001c, 0x0000001d
#elif DW2_REGION == DW2_REGION_DE
/* .data 68 B */
static u_int TitleLoadCharaData[17] = {
    0x00000016, 0x0000000b, 0x0000000e, 0x0000000f,
    0x00000020, 0x00000019, 0x0000001c, 0x00000011,
    0x0000000b, 0x00000018, 0x00000011, 0x0000000a,
    0x00000016, 0x00000028, 0x0000001f, 0x00000010,
    0x0000001e
#else
/* .data 44 B */
static u_int TitleLoadCharaData[11] = {
    0x00000018, 0x00000019, 0x00000021, 0x0000000a,
    0x00000016, 0x00000019, 0x0000000b, 0x0000000e,
    0x00000013, 0x00000018, 0x00000011
#endif
};
/* .data 32 B */
static u_int TitleFontTexInfo[8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000100, 0x00000030
};
/* .data 16 B */
static u_int TitleCrystalDefRot[4] = {
    0x3ca0d97c, 0x3c8efa35, 0x3c80adfd
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .data 32 B */
static void *TitleUrawazaSetFunc[8] = {
    force_can_play_char, force_can_play_gi_char, force_can_play_go_char, force_can_play_shoku_char,
    force_can_use_sound, force_can_use_op_edit, force_can_select_force, force_can_play_stage
};
#else
/* .data 32 B */
static u_int TitleUrawazaSetFunc[8] = {
    (u_int)force_can_play_char, (u_int)force_can_play_gi_char, (u_int)force_can_play_go_char, (u_int)force_can_play_shoku_char,
    (u_int)force_can_use_sound, (u_int)force_can_use_op_edit, (u_int)force_can_select_force, (u_int)force_can_play_stage
};
#endif
/* .rodata 512 B */
static const u_int TitleUrawazaPad[128] = {
#if DW2_REGION >= DW2_REGION_EU
#elif DW2_REGION >= DW2_REGION_US
    0x00000800, 0x00000000, 0x00008000, 0x00000000,
    0x00000200, 0x00000000, 0x00008000, 0x00000000,
    0x00000200, 0x00000000, 0x00008000, 0x00000000,
    0x00000800, 0x00000000, 0x00008000, 0x00000000,
    0x00000800, 0x00000000, 0x00000800, 0x00000000,
    0x00000200, 0x00000000, 0x00000200, 0x00000000,
#endif
    0x00008000, 0x00000000, 0x00008000, 0x00000000,
#if DW2_REGION >= DW2_REGION_EU
    0x00000200, 0x00000000, 0x00000800, 0x00000000,
    0x00000100, 0x00000000, 0x00000400, 0x00000000,
#elif DW2_REGION >= DW2_REGION_US
#else
    0x00000200, 0x00000000, 0x00000800, 0x00000000,
    0x00000100, 0x00000000, 0x00000400, 0x00000000,
#endif
    0x00008000, 0x00000000, 0x00008000, 0x00000000,
#if DW2_REGION >= DW2_REGION_EU
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
    0x00000100, 0x00000000, 0x00000400, 0x00000000,
    0x00000400, 0x00000000, 0x00008000, 0x00000000,
#elif DW2_REGION >= DW2_REGION_US
#else
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
    0x00000100, 0x00000000, 0x00000400, 0x00000000,
    0x00000400, 0x00000000, 0x00008000, 0x00000000,
#endif
    0x00008000, 0x00000000, 0x00008000, 0x00000000,
#if DW2_REGION >= DW2_REGION_EU
    0x00000400, 0x00000000, 0x00000400, 0x00000000,
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
#elif DW2_REGION >= DW2_REGION_US
    0x00000800, 0x00000000, 0x00000800, 0x00000000,
    0x00000200, 0x00000000, 0x00000200, 0x00000000,
#else
    0x00000400, 0x00000000, 0x00000400, 0x00000000,
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
#endif
    0x00008000, 0x00000000, 0x00008000, 0x00000000,
    0x00000200, 0x00000000, 0x00000200, 0x00000000,
#if DW2_REGION >= DW2_REGION_EU
#elif DW2_REGION >= DW2_REGION_US
    0x00008000, 0x00000000, 0x00008000, 0x00000000,
#endif
    0x00000800, 0x00000000, 0x00000800, 0x00000000,
#if DW2_REGION >= DW2_REGION_EU
#elif DW2_REGION >= DW2_REGION_US
    0x00008000, 0x00000000, 0x00008000, 0x00000000,
    0x00000200, 0x00000000, 0x00000100, 0x00000000,
#endif
    0x00000800, 0x00000000, 0x00000800, 0x00000000,
#if DW2_REGION >= DW2_REGION_EU
    0x00000800, 0x00000000, 0x00008000, 0x00000000,
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
    0x00000400, 0x00000000, 0x00000400, 0x00000000,
#elif DW2_REGION >= DW2_REGION_US
    0x00000800, 0x00000000, 0x00000400, 0x00000000,
    0x00000400, 0x00000000, 0x00000400, 0x00000000,
    0x00000400, 0x00000000, 0x00000800, 0x00000000,
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
    0x00000100, 0x00000000, 0x00000200, 0x00000000,
#else
    0x00000800, 0x00000000, 0x00008000, 0x00000000,
    0x00000100, 0x00000000, 0x00000100, 0x00000000,
    0x00000400, 0x00000000, 0x00000400, 0x00000000,
#endif
    0x00000200, 0x00000000, 0x00000200, 0x00000000,
#if DW2_REGION >= DW2_REGION_EU
    0x00000800, 0x00000000, 0x00000800, 0x00000000,
    0x00000800, 0x00000000, 0x00000200, 0x00000000,
    0x00000100, 0x00000000, 0x00000400, 0x00000000,
    0x00000800, 0x00000000, 0x00000200, 0x00000000,
    0x00000100, 0x00000000, 0x00000400, 0x00000000,
    0x00008100, 0x00000000, 0x00008100, 0x00000000,
    0x00008200, 0x00000000, 0x00008200, 0x00000000,
    0x00008400, 0x00000000, 0x00008400, 0x00000000,
    0x00008800, 0x00000000, 0x00008800, 0x00000000,
    0x00008200, 0x00000000, 0x00008200, 0x00000000,
    0x00008100, 0x00000000, 0x00008100, 0x00000000,
    0x00008800, 0x00000000, 0x00008800, 0x00000000,
    0x00008400, 0x00000000, 0x00008400
#elif DW2_REGION >= DW2_REGION_US
    0x00001200, 0x00000000, 0x00001100, 0x00000000,
    0x00001400, 0x00000000, 0x00001800, 0x00000000,
    0x00001200, 0x00000000, 0x00001100, 0x00000000,
    0x00001400, 0x00000000, 0x00001800, 0x00000000,
    0x00008100, 0x00000000, 0x00008200, 0x00000000,
    0x00008800, 0x00000000, 0x00008400, 0x00000000,
    0x00008100, 0x00000000, 0x00008200, 0x00000000,
    0x00008800, 0x00000000, 0x00008400
#else
    0x00000800, 0x00000000, 0x00000800, 0x00000000,
    0x00000800, 0x00000000, 0x00000200, 0x00000000,
    0x00000100, 0x00000000, 0x00000400, 0x00000000,
    0x00000800, 0x00000000, 0x00000200, 0x00000000,
    0x00000100, 0x00000000, 0x00000400, 0x00000000,
    0x00008100, 0x00000000, 0x00008100, 0x00000000,
    0x00008200, 0x00000000, 0x00008200, 0x00000000,
    0x00008400, 0x00000000, 0x00008400, 0x00000000,
    0x00008800, 0x00000000, 0x00008800, 0x00000000,
    0x00008200, 0x00000000, 0x00008200, 0x00000000,
    0x00008100, 0x00000000, 0x00008100, 0x00000000,
    0x00008800, 0x00000000, 0x00008800, 0x00000000,
    0x00008400, 0x00000000, 0x00008400
#endif
};
/* .sdata 4 B */
static u_int TitleBgColor[1] = {
    0x00000080
};
/* .sdata 4 B */
static u_int TitleStartDisp[1] = {
    0
};
/* .sdata 4 B */
static u_int TitleStartAlpha[1] = {
    0x00000080
};
/* .sdata 4 B */
static u_int TitleLoadDisp[1] = {
    0
};
/* .sdata 4 B */
static u_int TitleLoadTimer[1] = {
    0
};
/* .sdata 4 B */
static u_int TitleFadeColor[1] = {
    0x00000080
};
/* .sdata 4 B */
static u_int TitleFadeAlpha[1] = {
    0x00000080
};
/* .sdata 4 B */
static u_int TitleCrystalDisp[1] = {
#if DW2_REGION >= DW2_REGION_US
    0x00000003
#else
    0x00000002
#endif
};
/* .sdata 4 B */
static u_int TitleCrystalSelect[1] = {
    0
};
/* .sdata 4 B */
static u_int TitleCrystalTimer[1] = {
    0
};
/* .sdata 8 B */
u_int TitleModeTex0[2] = {
    0
};
/* .sdata 8 B */
u_int TitleContTex0[2] = {
    0
};
/* .sdata 8 B */
u_int TitleBaseTex0[2] = {
#if DW2_REGION >= DW2_REGION_US
    0
};
/* .sdata 8 B */
u_int TitleCont2Tex0[2] = {
#endif
    0
};
/* .sbss 8 B, size from next symbol */
static u_char TitleBgTex0[8];
/* .sbss 8 B, size from next symbol */
static u_char TitleStartTex0[8];
/* .sbss 4 B, size from next symbol */
static u_char TitleWorldTimer[4];
/* .bss 448 B, size from next symbol */
static u_char TitleBgPkt[448];
/* .bss 448 B, size from next symbol */
static u_char TitleStartPkt[448];
#if DW2_REGION == DW2_REGION_FR
/* .bss 7936 B, size from next symbol */
static u_char TitleLoadPkt[7936];
#elif DW2_REGION == DW2_REGION_DE
/* .bss 7104 B, size from next symbol */
static u_char TitleLoadPkt[7104];
#else
/* .bss 4608 B, size from next symbol */
static u_char TitleLoadPkt[4608];
#endif
/* .bss 384 B, size from next symbol */
static u_char TitleFadePkt[384];
/* .bss 16 B, size from next symbol */
static u_char TitleCrystalOnOff[16];
/* .bss 16 B, size from next symbol */
static u_char TitleCrystalRot[16];
/* .bss 48 B, size from next symbol */
static u_char TitleCrystalPos[48];
/* .bss 48 B, size from next symbol */
static u_char TitleCrystalCol[48];
/* .bss 64 B, size from next symbol */
static u_char TitlePadDataTable[64];
#if DW2_REGION == DW2_REGION_FR
/* 0x3deb90 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deb90[] = "bad_alloc";
/* 0x3e7a08 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7a08[1] = { 0x7f808080 };
#elif DW2_REGION == DW2_REGION_DE
/* 0x3de9c0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de9c0[] = "bad_alloc";
/* 0x3e7828 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7828[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3dd3d0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd3d0[] = "bad_alloc";
/* 0x3e6270 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e6270[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_US
/* 0x3d9a90 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9a90[] = "bad_alloc";
/* 0x3e28b0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e28b0[1] = { 0x7f808080 };
#else
/* 0x3b35a0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b35a0[] = "bad_alloc";
/* 0x3bc7f0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3bc7f0[1] = { 0x7f808080 };
#endif
