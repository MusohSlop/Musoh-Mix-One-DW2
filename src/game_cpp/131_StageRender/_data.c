/* Data of 131_StageRender.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py's vtable entry */
#endif

extern u_char __tf11CPlaneData2[];
extern u_char sym____11CPlaneData2[] __asm__("_$_11CPlaneData2");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_11CPlaneData2[2] __asm__("_vt$11CPlaneData2");
#else
extern const u_int sym__vt_11CPlaneData2[4] __asm__("_vt$11CPlaneData2");
#endif
static const u_int POSTBL_KANTO1_KANTO_TREE[150];
static const u_int POSTBL_KANTO1_KANTO_POT[48];
static const u_int POSTBL_KOUKIN1_KOUKIN_TREE[66];
static const u_int POSTBL_KOUKIN1_KOUKIN_TENT[48];
static const u_int POSTBL_CHOUHAN1_CHOUHAN_TREE[36];
static const u_int POSTBL_KOROUKAN_KOROUKAN_HATA[36];
static const u_int POSTBL_KOROUKAN_KOROUKAN_TREE[42];
static const u_int POSTBL_SEKIHEKI_SEKIHEKI_SHIP1[48];
static const u_int POSTBL_SEKIHEKI_SEKIHEKI_SHIP2[18];
static const u_int POSTBL_JYOUNAI_OKI_JOUNAI_OKI[60];
static u_int g_nStageID[1];
static u_int g_fRotate[1];
static u_int g_bVisible[1];
static u_char g_fogColor[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_char g_planeObj[144] __attribute__((aligned(16)));   /* x86-64: CPlaneObj2 is 0x90 bytes (131_StageRender) */
#else
static u_char g_planeObj[128];
#endif
static u_char g_planeData[16];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 16 B */
const struct __dw2_vte sym__vt_11CPlaneData2[2] __asm__("_vt$11CPlaneData2") = {
    { 0, 0, __tf11CPlaneData2 }, { 0, 0, sym____11CPlaneData2 }
};
#else
/* .rodata 16 B */
const u_int sym__vt_11CPlaneData2[4] __asm__("_vt$11CPlaneData2") = {
    0x00000000, (u_int)__tf11CPlaneData2, 0x00000000, (u_int)sym____11CPlaneData2
};
#endif
/* .rodata 600 B */
static const u_int POSTBL_KANTO1_KANTO_TREE[150] = {
    0x00000000, 0x00000000, 0x00000000, 0x44262094,
    0x00000000, 0xc20b7b40, 0x00000000, 0xc0490fdc,
    0x00000000, 0x45317ffc, 0x00000000, 0xc51091e7,
    0x00000000, 0x3fd33333, 0x00000000, 0x45b35ffe,
    0x00000000, 0xc151e6ff, 0x00000000, 0x00000000,
    0x00000000, 0x4410ffef, 0x00000000, 0xc45d6788,
    0x00000000, 0x3fc1cc18, 0x00000000, 0x44ac7ff8,
    0x00000000, 0xc469e788, 0x00000000, 0xc0084680,
    0x00000000, 0xc4d06f5d, 0x00000000, 0x422196c0,
    0x00000000, 0x00000000, 0x00000000, 0xc54df003,
    0x00000000, 0xc41922a0, 0x00000000, 0x00000000,
    0x00000000, 0xc5304004, 0x00000000, 0xc53a99e2,
    0x00000000, 0x3f245a1d, 0x00000000, 0xc59ed402,
    0x00000000, 0xc1a77900, 0x00000000, 0x00000000,
    0x00000000, 0xc58b6002, 0x00000000, 0xc4324798,
    0x00000000, 0xc00efa33, 0x00000000, 0xc533d804,
    0x00000000, 0x41c30e00, 0x00000000, 0x3ec8b439,
    0x00000000, 0x4529467f, 0x00000000, 0xc4bea536,
    0x00000000, 0x00000000, 0x00000000, 0x458ca000,
    0x00000000, 0xc423e790, 0x00000000, 0xbfb31c4c,
    0x00000000, 0xc44d0011, 0x00000000, 0xc48173c4,
    0x00000000, 0x403b9229, 0x00000000, 0xc52ea26a,
    0x00000000, 0xc5116c39, 0x00000000, 0xc00efa33,
    0x00000000, 0x45c5dbfc, 0x00000000, 0xc3aac438,
    0x00000000, 0x3ee76c8b, 0x00000000, 0xc5174004,
    0x00000000, 0xc4766788, 0x00000000, 0x00000000,
    0x00000000, 0xc4d0c008, 0x00000000, 0xc4766788,
    0x00000000, 0x3fc90fd8, 0x00000000, 0xc566f003,
    0x00000000, 0xc532e8a8, 0x00000000, 0x00000000,
    0x00000000, 0xc405df6c, 0x00000000, 0xc405b7b4,
    0x00000000, 0xc011eb85, 0x00000000, 0xc405df6c,
    0x00000000, 0x45363215, 0x00000000, 0x402d70b0,
    0x00000000, 0x441f7f59, 0x00000000, 0x453f435d,
    0x00000000, 0xbfd53f85, 0x00000000, 0x44a86ae9,
    0x00000000, 0x45551789, 0x00000000, 0xbfb2b8bf,
    0x00000000, 0x454d9ffc, 0x00000000, 0xc425c798,
    0x00000000, 0x3fd33333, 0x00000000, 0xc5b40002,
    0x00000000, 0xc31d8a80
};
/* .rodata 192 B */
static const u_int POSTBL_KANTO1_KANTO_POT[48] = {
    0x00000000, 0x40490fdc, 0x00000000, 0x43d1fffc,
    0x00000000, 0x437be1d2, 0x00000000, 0x40490fdc,
    0x00000000, 0x43d1fffc, 0x00000000, 0x449c7c3a,
    0x00000000, 0x40490fdc, 0x00000000, 0x43d1fffb,
    0x00000000, 0x450cbe1d, 0x00000000, 0x40490fdc,
    0x00000000, 0x43d1fffd, 0x00000000, 0x453b9e1d,
    0x00000000, 0x00000000, 0x00000000, 0xc3d20053,
    0x00000000, 0x453b9e1d, 0x00000000, 0x00000000,
    0x00000000, 0xc3d20054, 0x00000000, 0x437be1ae,
    0x00000000, 0x00000000, 0x00000000, 0xc3d20055,
    0x00000000, 0x450cbe1f, 0x00000000, 0x00000000,
    0x00000000, 0xc3d20054, 0x00000000, 0x449c7c3e
};
/* .rodata 264 B */
static const u_int POSTBL_KOUKIN1_KOUKIN_TREE[66] = {
    0x00000000, 0x00000000, 0x00000000, 0x443b8000,
    0x00000000, 0xc57a0000, 0x00000000, 0x00000000,
    0x00000000, 0x4576e000, 0x00000000, 0x4541c000,
    0x00000000, 0x00000000, 0x00000000, 0x45674000,
    0x00000000, 0x44ed8000, 0x00000000, 0x00000000,
    0x00000000, 0xc53b8000, 0x00000000, 0xc5802000,
    0x00000000, 0x00000000, 0x00000000, 0xc587f000,
    0x00000000, 0x458fc000, 0x00000000, 0x00000000,
    0x00000000, 0x44e74000, 0x00000000, 0xc528c000,
    0x00000000, 0x00000000, 0x00000000, 0x45a73000,
    0x44840000, 0xc5610000, 0x00000000, 0x00000000,
    0x00000000, 0xc4d71215, 0x00000000, 0x44a28000,
    0x00000000, 0x00000000, 0x00000000, 0x455de000,
    0x00000000, 0xc5066000, 0x00000000, 0x00000000,
    0x00000000, 0xc43b8000, 0x00000000, 0x44c80000,
    0x00000000, 0x00000000, 0x00000000, 0xc50ca000,
    0x00000000, 0x451f6000
};
/* .rodata 192 B */
static const u_int POSTBL_KOUKIN1_KOUKIN_TENT[48] = {
    0x00000000, 0xbfc90fd8, 0x00000000, 0x454b2000,
    0xbd179075, 0x43fa0000, 0x00000000, 0xbfc90fd8,
    0x00000000, 0x454b2000, 0xbd179075, 0x44bb8000,
    0x00000000, 0xbfc90fd8, 0x00000000, 0x454b2000,
    0xbd179075, 0xc4bb8000, 0x00000000, 0x00000000,
    0x00000000, 0xc4dac000, 0xbd179075, 0xc55ac000,
    0x00000000, 0x00000000, 0x00000000, 0xc43b8000,
    0xbd179075, 0xc55ac000, 0x00000000, 0x00000000,
    0x00000000, 0x437a0000, 0xbd179075, 0xc55ac000,
    0x00000000, 0x00000000, 0x00000000, 0x449c4000,
    0xbd179075, 0xc55ac000, 0x00000000, 0xbfc90fd8,
    0x00000000, 0x454b2000, 0xbd179075, 0xc3fa0000
};
/* .rodata 144 B */
static const u_int POSTBL_CHOUHAN1_CHOUHAN_TREE[36] = {
    0x00000000, 0x00000000, 0x00000000, 0x44116311,
    0x00000000, 0xc3d34842, 0x00000000, 0x00000000,
    0x00000000, 0xc4badeaf, 0x00000000, 0xc53532b5,
    0x00000000, 0x00000000, 0x00000000, 0x4428f562,
    0x00000000, 0xc54ba044, 0x00000000, 0x00000000,
    0x00000000, 0x449bf594, 0x00000000, 0x448f8583,
    0x00000000, 0x00000000, 0x00000000, 0xc461e086,
    0x00000000, 0xc42a7102, 0x00000000, 0x00000000,
    0x00000000, 0xc4933bf8, 0x00000000, 0x42b92473
};
/* .rodata 144 B */
static const u_int POSTBL_KOROUKAN_KOROUKAN_HATA[36] = {
    0x00000000, 0xc0490fdc, 0x00000000, 0xc4bb8001,
    0x44820334, 0x44fa0002, 0x00000000, 0xc0490fdc,
    0x00000000, 0xc3fa0000, 0x44820334, 0x44dac000,
    0x00000000, 0xc0490fdc, 0x00000000, 0x00000000,
    0x44820334, 0x44dac000, 0x00000000, 0xc0490fdc,
    0x00000000, 0x44bb8000, 0x44820334, 0x44dabffe,
    0x00000000, 0xc0490fdc, 0x00000000, 0x44fa0000,
    0x44820334, 0x44dac000, 0x00000000, 0xc0490fdc,
    0x00000000, 0x453b8000, 0x44820334, 0x44fa0000
};
/* .rodata 168 B */
static const u_int POSTBL_KOROUKAN_KOROUKAN_TREE[42] = {
    0x00000000, 0x00000000, 0x00000000, 0x450ca000,
    0x00000000, 0x449c4000, 0x00000000, 0x00000000,
    0x00000000, 0x452be000, 0x00000000, 0x44bb8000,
    0x00000000, 0x00000000, 0x00000000, 0xc5947000,
    0x00000000, 0xc37a0000, 0x00000000, 0x00000000,
    0x00000000, 0xc58ca000, 0x00000000, 0x437a0000,
    0x00000000, 0x00000000, 0x00000000, 0xc5834000,
    0x00000000, 0x44480000, 0x00000000, 0x00000000,
    0x00000000, 0x456a6000, 0x00000000, 0x443b8000,
    0x00000000, 0x00000000, 0x00000000, 0x455ac000,
    0x00000000, 0x449c4000
};
/* .rodata 192 B */
static const u_int POSTBL_SEKIHEKI_SEKIHEKI_SHIP1[48] = {
    0x00000000, 0x00000000, 0x00000000, 0xc4cd0000,
    0x00000000, 0xc51c4000, 0x00000000, 0xbf860a96,
    0x00000000, 0xc54d9fff, 0x00000000, 0xc5ccb000,
    0x00000000, 0xbf5f66f9, 0x00000000, 0xc505c000,
    0x00000000, 0xc5abe000, 0x00000000, 0xc0060a91,
    0x00000000, 0x45d66000, 0x00000000, 0xc50ca000,
    0x00000000, 0xc0060a91, 0x00000000, 0x460e5800,
    0x00000000, 0xc49c4000, 0x00000000, 0xc0060a91,
    0x00000000, 0x461a1000, 0x00000000, 0xc3fa0000,
    0x00000000, 0xc0060a91, 0x00000000, 0x45807000,
    0x00000000, 0xc51c4000, 0x00000000, 0xbf5f66f9,
    0x00000000, 0xc5408000, 0x00000000, 0xc576e000
};
/* .rodata 72 B */
static const u_int POSTBL_SEKIHEKI_SEKIHEKI_SHIP2[18] = {
    0x00000000, 0x00000000, 0x00000000, 0xc53b8000,
    0x419ccf00, 0xc4dac006, 0x00000000, 0x00000000,
    0x00000000, 0x43fa0000, 0x419ccf00, 0xc4dac006,
    0x00000000, 0x00000000, 0x00000000, 0xc5e10000,
    0x419ccf00, 0x4395ffe7
};
/* .rodata 240 B */
static const u_int POSTBL_JYOUNAI_OKI_JOUNAI_OKI[60] = {
    0x00000000, 0x00000000, 0x00000000, 0xc37f0001,
    0x00000000, 0x43af0000, 0x00000000, 0x00000000,
    0x00000000, 0xc37f0001, 0x00000000, 0x446a6003,
    0x00000000, 0x00000000, 0x00000000, 0xc37f0001,
    0x00000000, 0xc3af0000, 0x00000000, 0x00000000,
    0x00000000, 0xc37f0001, 0x00000000, 0xc46d8000,
    0x00000000, 0x3fc90fd8, 0x00000000, 0xc2aa0000,
    0x00000000, 0x45278001, 0x00000000, 0x3fc90fd8,
    0x00000000, 0x43110000, 0x00000000, 0x45278001,
    0x00000000, 0xbfc90fd8, 0x00000000, 0xc2aa0003,
    0x00000000, 0xc5278000, 0x00000000, 0xbfc90fd8,
    0x00000000, 0x43110000, 0x00000000, 0xc5278000,
    0x00000000, 0x00000000, 0x00000000, 0xc43cc000,
    0x00000000, 0x43aeffff, 0x00000000, 0x00000000,
    0x00000000, 0xc43cc000, 0x00000000, 0xc3af0001
};
/* .sdata 4 B */
static u_int g_nStageID[1] = {
    0xffffffff
};
/* .sdata 4 B */
static u_int g_fRotate[1] = {
    0
};
/* .sdata 4 B */
static u_int g_bVisible[1] = {
    0
};
/* .sbss 4 B, size from next symbol */
static u_char g_fogColor[4];
/* .bss 128 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_char g_planeObj[144] __attribute__((aligned(16)));   /* x86-64: CPlaneObj2 is 0x90 bytes (131_StageRender) */
#else
static u_char g_planeObj[128];
#endif
/* .bss 16 B, size from next symbol */
static u_char g_planeData[16];
#if DW2_REGION == DW2_REGION_FR
/* 0x3e02e0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e02e0[] = "16CCollisionObject";
/* 0x3e02f8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e02f8[] = "10CSdfReader";
/* 0x3e0308 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0308[] = "7CCamera";
/* 0x3e0bc0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0bc0[] = "bad_alloc";
/* 0x3e0bf0 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0bf0[] = "(DAYTIME  ";
/* 0x3e0c00 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0c00[] = "(EVENING  ";
/* 0x3e0c10 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0c10[] = "(TWILIGHT ";
/* 0x3e0c20 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0c20[] = "(NIGHT    ";
/* 0x3e0c30 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0c30[] = "--- Light Type ---\n";
/* 0x3e0c48 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0c48[] = "PARALLEL\n";
/* 0x3e0c58 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0c58[] = "VERTEX COLOR\n";
/* 0x3e0f58 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0f58[] = "--- Camera Info ---\n";
/* 0x3e0fb0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0fb0[] = "[ORTHO]\n";
/* 0x3e0fc0 .rodata 15 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0fc0[] = "[PERSPECTIVE]\n";
/* 0x3e0fe8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0fe8[] = "PERSPECTIVE\n";
/* 0x3e1010 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1010[] = "--- Screen Info ---\n";
/* 0x3e1038 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1038[] = "TRUE COLOR (RGBA32)\n";
/* 0x3e1050 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1050[] = "HI COLOR (RGBA16)\n";
/* 0x3e1078 .rodata 23 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1078[] = "[TRUE COLOR (RGBA32)]\n";
/* 0x3e1090 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1090[] = "[HI COLOR (RGBA16)]\n";
/* 0x3e10a8 .rodata 24 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e10a8[] = "--- Screen Capture ---\n";
/* 0x3e10c0 .rodata 32 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e10c0[] = "Push UP button to print screen\n";
/* 0x3e10e0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e10e0[] = "--- Debug Info ---\n";
/* 0x3e1130 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1130[] = "--- FOG ---\n";
/* 0x3e1218 .rodata 28 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1218[] = "--- Save Light Setting ---\n";
/* 0x3e1238 .rodata 30 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1238[] = "Push UP button to save light\n";
/* 0x3e1690 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1690[] = "16CCollisionObject";
/* 0x3e16a8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e16a8[] = "10CSdfReader";
/* 0x3e16b8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e16b8[] = "7CCamera";
/* 0x3e16c8 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e16c8[] = "Q22FU5CFile";
/* 0x3e16d8 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e16d8[] = "bad_alloc";
/* 0x3e7b78 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7b78[1] = { 0x7f808080 };
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e0110 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0110[] = "16CCollisionObject";
/* 0x3e0128 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0128[] = "10CSdfReader";
/* 0x3e0138 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0138[] = "7CCamera";
/* 0x3e09f0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e09f0[] = "bad_alloc";
/* 0x3e0a20 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0a20[] = "(DAYTIME  ";
/* 0x3e0a30 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0a30[] = "(EVENING  ";
/* 0x3e0a40 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0a40[] = "(TWILIGHT ";
/* 0x3e0a50 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0a50[] = "(NIGHT    ";
/* 0x3e0a60 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0a60[] = "--- Light Type ---\n";
/* 0x3e0a78 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0a78[] = "PARALLEL\n";
/* 0x3e0a88 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0a88[] = "VERTEX COLOR\n";
/* 0x3e0d88 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0d88[] = "--- Camera Info ---\n";
/* 0x3e0de0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0de0[] = "[ORTHO]\n";
/* 0x3e0df0 .rodata 15 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0df0[] = "[PERSPECTIVE]\n";
/* 0x3e0e18 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0e18[] = "PERSPECTIVE\n";
/* 0x3e0e40 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0e40[] = "--- Screen Info ---\n";
/* 0x3e0e68 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0e68[] = "TRUE COLOR (RGBA32)\n";
/* 0x3e0e80 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0e80[] = "HI COLOR (RGBA16)\n";
/* 0x3e0ea8 .rodata 23 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0ea8[] = "[TRUE COLOR (RGBA32)]\n";
/* 0x3e0ec0 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0ec0[] = "[HI COLOR (RGBA16)]\n";
/* 0x3e0ed8 .rodata 24 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0ed8[] = "--- Screen Capture ---\n";
/* 0x3e0ef0 .rodata 32 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0ef0[] = "Push UP button to print screen\n";
/* 0x3e0f10 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0f10[] = "--- Debug Info ---\n";
/* 0x3e0f60 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0f60[] = "--- FOG ---\n";
/* 0x3e1048 .rodata 28 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1048[] = "--- Save Light Setting ---\n";
/* 0x3e1068 .rodata 30 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1068[] = "Push UP button to save light\n";
/* 0x3e14c0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e14c0[] = "16CCollisionObject";
/* 0x3e14d8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e14d8[] = "10CSdfReader";
/* 0x3e14e8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e14e8[] = "7CCamera";
/* 0x3e14f8 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e14f8[] = "Q22FU5CFile";
/* 0x3e1508 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1508[] = "bad_alloc";
/* 0x3e7998 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7998[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3deb20 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deb20[] = "16CCollisionObject";
/* 0x3deb38 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deb38[] = "10CSdfReader";
/* 0x3deb48 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deb48[] = "7CCamera";
/* 0x3df400 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df400[] = "bad_alloc";
/* 0x3df430 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df430[] = "(DAYTIME  ";
/* 0x3df440 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df440[] = "(EVENING  ";
/* 0x3df450 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df450[] = "(TWILIGHT ";
/* 0x3df460 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df460[] = "(NIGHT    ";
/* 0x3df470 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df470[] = "--- Light Type ---\n";
/* 0x3df488 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df488[] = "PARALLEL\n";
/* 0x3df498 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df498[] = "VERTEX COLOR\n";
/* 0x3df798 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df798[] = "--- Camera Info ---\n";
/* 0x3df7f0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df7f0[] = "[ORTHO]\n";
/* 0x3df800 .rodata 15 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df800[] = "[PERSPECTIVE]\n";
/* 0x3df828 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df828[] = "PERSPECTIVE\n";
/* 0x3df850 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df850[] = "--- Screen Info ---\n";
/* 0x3df878 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df878[] = "TRUE COLOR (RGBA32)\n";
/* 0x3df890 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df890[] = "HI COLOR (RGBA16)\n";
/* 0x3df8b8 .rodata 23 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df8b8[] = "[TRUE COLOR (RGBA32)]\n";
/* 0x3df8d0 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df8d0[] = "[HI COLOR (RGBA16)]\n";
/* 0x3df8e8 .rodata 24 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df8e8[] = "--- Screen Capture ---\n";
/* 0x3df900 .rodata 32 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df900[] = "Push UP button to print screen\n";
/* 0x3df920 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df920[] = "--- Debug Info ---\n";
/* 0x3df970 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df970[] = "--- FOG ---\n";
/* 0x3dfa58 .rodata 28 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfa58[] = "--- Save Light Setting ---\n";
/* 0x3dfa78 .rodata 30 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfa78[] = "Push UP button to save light\n";
/* 0x3dfed0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfed0[] = "16CCollisionObject";
/* 0x3dfee8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfee8[] = "10CSdfReader";
/* 0x3dfef8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfef8[] = "7CCamera";
/* 0x3dff08 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dff08[] = "Q22FU5CFile";
/* 0x3dff18 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dff18[] = "bad_alloc";
/* 0x3e63e0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e63e0[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_US
/* 0x3db1e0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3db1e0[] = "16CCollisionObject";
/* 0x3db1f8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3db1f8[] = "10CSdfReader";
/* 0x3db208 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3db208[] = "7CCamera";
/* 0x3dbac0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbac0[] = "bad_alloc";
/* 0x3dbaf0 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbaf0[] = "(DAYTIME  ";
/* 0x3dbb00 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbb00[] = "(EVENING  ";
/* 0x3dbb10 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbb10[] = "(TWILIGHT ";
/* 0x3dbb20 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbb20[] = "(NIGHT    ";
/* 0x3dbb30 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbb30[] = "--- Light Type ---\n";
/* 0x3dbb48 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbb48[] = "PARALLEL\n";
/* 0x3dbb58 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbb58[] = "VERTEX COLOR\n";
/* 0x3dbe58 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbe58[] = "--- Camera Info ---\n";
/* 0x3dbeb0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbeb0[] = "[ORTHO]\n";
/* 0x3dbec0 .rodata 15 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbec0[] = "[PERSPECTIVE]\n";
/* 0x3dbee8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbee8[] = "PERSPECTIVE\n";
/* 0x3dbf10 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbf10[] = "--- Screen Info ---\n";
/* 0x3dbf38 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbf38[] = "TRUE COLOR (RGBA32)\n";
/* 0x3dbf50 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbf50[] = "HI COLOR (RGBA16)\n";
/* 0x3dbf78 .rodata 23 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbf78[] = "[TRUE COLOR (RGBA32)]\n";
/* 0x3dbf90 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbf90[] = "[HI COLOR (RGBA16)]\n";
/* 0x3dbfa8 .rodata 24 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbfa8[] = "--- Screen Capture ---\n";
/* 0x3dbfc0 .rodata 32 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbfc0[] = "Push UP button to print screen\n";
/* 0x3dbfe0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dbfe0[] = "--- Debug Info ---\n";
/* 0x3dc030 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc030[] = "--- FOG ---\n";
/* 0x3dc118 .rodata 28 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc118[] = "--- Save Light Setting ---\n";
/* 0x3dc138 .rodata 30 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc138[] = "Push UP button to save light\n";
/* 0x3dc590 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc590[] = "16CCollisionObject";
/* 0x3dc5a8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc5a8[] = "10CSdfReader";
/* 0x3dc5b8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc5b8[] = "7CCamera";
/* 0x3dc5c8 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc5c8[] = "Q22FU5CFile";
/* 0x3dc5d8 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc5d8[] = "bad_alloc";
/* 0x3e2a20 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e2a20[1] = { 0x7f808080 };
#else
/* 0x3b4cf0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4cf0[] = "16CCollisionObject";
/* 0x3b4d08 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4d08[] = "10CSdfReader";
/* 0x3b4d18 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4d18[] = "7CCamera";
/* 0x3b55d0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b55d0[] = "bad_alloc";
/* 0x3b5600 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5600[] = "(DAYTIME  ";
/* 0x3b5610 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5610[] = "(EVENING  ";
/* 0x3b5620 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5620[] = "(TWILIGHT ";
/* 0x3b5630 .rodata 11 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5630[] = "(NIGHT    ";
/* 0x3b5640 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5640[] = "--- Light Type ---\n";
/* 0x3b5658 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5658[] = "PARALLEL\n";
/* 0x3b5668 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5668[] = "VERTEX COLOR\n";
/* 0x3b5968 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5968[] = "--- Camera Info ---\n";
/* 0x3b59c0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b59c0[] = "[ORTHO]\n";
/* 0x3b59d0 .rodata 15 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b59d0[] = "[PERSPECTIVE]\n";
/* 0x3b59f8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b59f8[] = "PERSPECTIVE\n";
/* 0x3b5a20 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5a20[] = "--- Screen Info ---\n";
/* 0x3b5a48 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5a48[] = "TRUE COLOR (RGBA32)\n";
/* 0x3b5a60 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5a60[] = "HI COLOR (RGBA16)\n";
/* 0x3b5a88 .rodata 23 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5a88[] = "[TRUE COLOR (RGBA32)]\n";
/* 0x3b5aa0 .rodata 21 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5aa0[] = "[HI COLOR (RGBA16)]\n";
/* 0x3b5ab8 .rodata 24 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5ab8[] = "--- Screen Capture ---\n";
/* 0x3b5ad0 .rodata 32 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5ad0[] = "Push UP button to print screen\n";
/* 0x3b5af0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5af0[] = "--- Debug Info ---\n";
/* 0x3b5b40 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5b40[] = "--- FOG ---\n";
/* 0x3b5c28 .rodata 28 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5c28[] = "--- Save Light Setting ---\n";
/* 0x3b5c48 .rodata 30 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b5c48[] = "Push UP button to save light\n";
/* 0x3b60a0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b60a0[] = "16CCollisionObject";
/* 0x3b60b8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b60b8[] = "10CSdfReader";
/* 0x3b60c8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b60c8[] = "7CCamera";
/* 0x3b60d8 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b60d8[] = "Q22FU5CFile";
/* 0x3b60e8 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b60e8[] = "bad_alloc";
/* 0x3bc960 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3bc960[1] = { 0x7f808080 };
#endif
