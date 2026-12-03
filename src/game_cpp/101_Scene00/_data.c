/* Data of 101_Scene00.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py's vtable entry */
#endif

extern u_char Clear__10CBaseScene[];
extern u_char CreateFromSDF__13CSceneManagerPUI80[];
extern u_char CreateFromSdfReader__13CSceneManager[];
extern u_char Create__10CBaseSceness[];
extern u_char Finish__8CScene00[];
extern u_char Init__8CScene00RC13_SOpeningInfo[];
extern u_char ReadFromSDF__13CSceneManagerPCc[];
extern u_char RenderScene__8CScene00PUi[];
extern u_char SetDisplayInfo__13CSceneManageriiiiffs[];
extern u_char Update__8CScene00[];
extern u_char __tf8CScene00[];
extern u_char __tfQ22FU5CFile[];
extern u_char sym____8CScene00[] __asm__("_$_8CScene00");
extern u_char sym____Q22FU5CFile[] __asm__("_$_Q22FU5CFile");

extern u_int g_sprite[52];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int g_fileLoading[24] __attribute__((aligned(16)));
#else
extern u_int g_fileLoading[10];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int g_fileMain[24] __attribute__((aligned(16)));
#else
extern u_int g_fileMain[10];
#endif
extern u_int g_sdfRange[968];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_Q22FU5CFile[2] __asm__("_vt$Q22FU5CFile");
#else
extern const u_int sym__vt_Q22FU5CFile[4] __asm__("_vt$Q22FU5CFile");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene00[12] __asm__("_vt$8CScene00");
#else
extern const u_int sym__vt_8CScene00[24] __asm__("_vt$8CScene00");
#endif
static const u_int MODEL2FTX_TABLE[87];
static u_int g_nFadeIn[1];
static u_int g_nFadeOut[1];
static u_int g_nFadeStep[1];
static u_int g_nLoadRangeNum[1];
static u_int g_nLoadCount[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int g_pArena[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char g_pArena[4];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int g_pCurrentArena[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char g_pCurrentArena[4];
#endif
static u_char g_displayList[256];
static u_char bUseTexture[232];
static u_char bUseModel[352];
static u_char bUseMotion[1272];
static u_char bUseUserData[96];

/* .data 208 B */
u_int g_sprite[52] = {
    0
};
/* .data 40 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 48 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int g_fileLoading[24] __attribute__((aligned(16))) = {
    0
};
#else
u_int g_fileLoading[10] = {
    0
};
#endif
/* .data 40 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 48 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int g_fileMain[24] __attribute__((aligned(16))) = {
    0
};
#else
u_int g_fileMain[10] = {
    0
};
#endif
/* .data 3872 B */
u_int g_sdfRange[968] = {
    0
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 16 B */
const struct __dw2_vte sym__vt_Q22FU5CFile[2] __asm__("_vt$Q22FU5CFile") = {
    { 0, 0, __tfQ22FU5CFile }, { 0, 0, sym____Q22FU5CFile }
};
#else
/* .rodata 16 B */
const u_int sym__vt_Q22FU5CFile[4] __asm__("_vt$Q22FU5CFile") = {
    0x00000000, (u_int)__tfQ22FU5CFile, 0x00000000, (u_int)sym____Q22FU5CFile
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene00[12] __asm__("_vt$8CScene00") = {
    { 0, 0, __tf8CScene00 }, { 0, 0, sym____8CScene00 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene00 },
    { 0, 0, RenderScene__8CScene00PUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene00RC13_SOpeningInfo }, { 0, 0, Finish__8CScene00 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene00[24] __asm__("_vt$8CScene00") = {
    0x00000000, (u_int)__tf8CScene00, 0x00000000, (u_int)sym____8CScene00,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene00,
    0x00000000, (u_int)RenderScene__8CScene00PUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene00RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene00
};
#endif
/* .rodata 348 B */
static const u_int MODEL2FTX_TABLE[87] = {
    0x00000005, 0x00000006, 0x00000007, 0x00000008,
    0x00000009, 0x0000000a, 0x0000000b, 0x0000000c,
    0x0000000d, 0x0000000e, 0x0000000f, 0x00000010,
    0x00000011, 0x00000012, 0x00000013, 0x00000014,
    0x00000015, 0x00000016, 0x00000017, 0x00000018,
    0x00000019, 0x0000001a, 0x0000001b, 0x0000001c,
    0x0000001d, 0x0000001e, 0x0000001f, 0x00000020,
    0x00000021, 0x00000022, 0x00000023, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000004, 0x00000024, 0x00000025,
    0x00000026, 0x00000027, 0x00000028, 0x00000029,
    0x0000002a, 0x0000002b, 0x00000001, 0x0000002c,
    0x0000002d, 0x00000025, 0x0000002e, 0x00000026,
    0x00000027, 0x0000002f, 0x00000030, 0x00000028,
    0x00000031, 0x00000032, 0x00000029, 0x00000033,
    0x00000034, 0x0000002a, 0x00000035, 0x0000002b,
    0x00000002, 0x00000036, 0x0000002a, 0x00000037,
    0x00000038, 0x00000000, 0x00000003
};
/* .sdata 4 B */
static u_int g_nFadeIn[1] = {
    0
};
/* .sdata 4 B */
static u_int g_nFadeOut[1] = {
    0
};
/* .sdata 4 B */
static u_int g_nFadeStep[1] = {
    0
};
/* .sdata 4 B */
static u_int g_nLoadRangeNum[1] = {
    0
};
/* .sdata 4 B */
static u_int g_nLoadCount[1] = {
    0
};
/* .sbss 4 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int g_pArena[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char g_pArena[4];
#endif
/* .sbss 4 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int g_pCurrentArena[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char g_pCurrentArena[4];
#endif
/* .bss 256 B, size from next symbol */
static u_char g_displayList[256];
/* .bss 232 B, size from next symbol */
static u_char bUseTexture[232];
/* .bss 352 B, size from next symbol */
static u_char bUseModel[352];
/* .bss 1272 B, size from next symbol */
static u_char bUseMotion[1272];
/* .bss 96 B, size from next symbol */
static u_char bUseUserData[96];
#if DW2_REGION == DW2_REGION_FR
/* 0x3df3a8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df3a8[] = "17CEulerInteraction";
/* 0x3df3d0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df3d0[] = "16CCollisionObject";
/* 0x3df3e8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df3e8[] = "10CSdfReader";
/* 0x3df3f8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df3f8[] = "7CCamera";
/* 0x3df568 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df568[] = "bad_alloc";
/* 0x3e7ac0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7ac0[1] = { 0x7f808080 };
#elif DW2_REGION == DW2_REGION_DE
/* 0x3df1d8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df1d8[] = "17CEulerInteraction";
/* 0x3df200 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df200[] = "16CCollisionObject";
/* 0x3df218 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df218[] = "10CSdfReader";
/* 0x3df228 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df228[] = "7CCamera";
/* 0x3df398 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df398[] = "bad_alloc";
/* 0x3e78e0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e78e0[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3ddbe8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddbe8[] = "17CEulerInteraction";
/* 0x3ddc10 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddc10[] = "16CCollisionObject";
/* 0x3ddc28 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddc28[] = "10CSdfReader";
/* 0x3ddc38 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddc38[] = "7CCamera";
/* 0x3ddda8 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddda8[] = "bad_alloc";
/* 0x3e6328 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e6328[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_US
/* 0x3da2a8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da2a8[] = "17CEulerInteraction";
/* 0x3da2d0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da2d0[] = "16CCollisionObject";
/* 0x3da2e8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da2e8[] = "10CSdfReader";
/* 0x3da2f8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da2f8[] = "7CCamera";
/* 0x3da468 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da468[] = "bad_alloc";
/* 0x3e2968 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e2968[1] = { 0x7f808080 };
#else
/* 0x3b3db8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3db8[] = "17CEulerInteraction";
/* 0x3b3de0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3de0[] = "16CCollisionObject";
/* 0x3b3df8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3df8[] = "10CSdfReader";
/* 0x3b3e08 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3e08[] = "7CCamera";
/* 0x3b3f78 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3f78[] = "bad_alloc";
/* 0x3bc8a8 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3bc8a8[1] = { 0x7f808080 };
#endif
