/* Data of 082_BaseScene.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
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
extern u_char ReadFromSDF__13CSceneManagerPCc[];
extern u_char RenderScene__10CBaseScenePUi[];
extern u_char SetDisplayInfo__13CSceneManageriiiiffs[];
extern u_char Update__10CBaseScene[];
extern u_char __pure_virtual[];
extern u_char __tf10CBaseScene[];
extern u_char __tf7CCamera[];
extern u_char sym____10CBaseScene[] __asm__("_$_10CBaseScene");
extern u_char sym____7CCamera[] __asm__("_$_7CCamera");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_leaderArray[8198] __asm__("_10CBaseScene$m_leaderArray") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_leaderArray[4099] __asm__("_10CBaseScene$m_leaderArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_horseArray[8198] __asm__("_10CBaseScene$m_horseArray") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_horseArray[4099] __asm__("_10CBaseScene$m_horseArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_soldierArray[8198] __asm__("_10CBaseScene$m_soldierArray") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_soldierArray[4099] __asm__("_10CBaseScene$m_soldierArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_clothDataArray[8204] __asm__("_10CBaseScene$m_clothDataArray") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_clothDataArray[4099] __asm__("_10CBaseScene$m_clothDataArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_clothArray[8198] __asm__("_10CBaseScene$m_clothArray") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_clothArray[4099] __asm__("_10CBaseScene$m_clothArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_stageArray[8204] __asm__("_10CBaseScene$m_stageArray") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_stageArray[4099] __asm__("_10CBaseScene$m_stageArray");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_10CBaseScene[12] __asm__("_vt$10CBaseScene");
#else
extern const u_int sym__vt_10CBaseScene[24] __asm__("_vt$10CBaseScene");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_7CCamera[2] __asm__("_vt$7CCamera");
#else
extern const u_int sym__vt_7CCamera[4] __asm__("_vt$7CCamera");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_pData[2] __asm__("_10CBaseScene$m_pData") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_pData[1] __asm__("_10CBaseScene$m_pData");
#endif
extern u_int sym__10CBaseScene_m_pOpeningInfo[1] __asm__("_10CBaseScene$m_pOpeningInfo");
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_pLocus[2] __asm__("_10CBaseScene$m_pLocus") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_pLocus[1] __asm__("_10CBaseScene$m_pLocus");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_pEffect2D[2] __asm__("_10CBaseScene$m_pEffect2D") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_pEffect2D[1] __asm__("_10CBaseScene$m_pEffect2D");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_pEffect3D[2] __asm__("_10CBaseScene$m_pEffect3D") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_pEffect3D[1] __asm__("_10CBaseScene$m_pEffect3D");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_pLightMotion[2] __asm__("_10CBaseScene$m_pLightMotion") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_pLightMotion[1] __asm__("_10CBaseScene$m_pLightMotion");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__10CBaseScene_m_pCameraMotion[2] __asm__("_10CBaseScene$m_pCameraMotion") __attribute__((aligned(16)));
#else
extern u_int sym__10CBaseScene_m_pCameraMotion[1] __asm__("_10CBaseScene$m_pCameraMotion");
#endif
static u_char ALPHA_RSQRT3[4];

/* .data 16396 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32792 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_leaderArray[8198] __asm__("_10CBaseScene$m_leaderArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_leaderArray[4099] __asm__("_10CBaseScene$m_leaderArray") = {
    0
};
#endif
/* .data 16396 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32792 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_horseArray[8198] __asm__("_10CBaseScene$m_horseArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_horseArray[4099] __asm__("_10CBaseScene$m_horseArray") = {
    0
};
#endif
/* .data 16396 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32792 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_soldierArray[8198] __asm__("_10CBaseScene$m_soldierArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_soldierArray[4099] __asm__("_10CBaseScene$m_soldierArray") = {
    0
};
#endif
/* .data 16396 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32784 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_clothDataArray[8204] __asm__("_10CBaseScene$m_clothDataArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_clothDataArray[4099] __asm__("_10CBaseScene$m_clothDataArray") = {
    0
};
#endif
/* .data 16396 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32792 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_clothArray[8198] __asm__("_10CBaseScene$m_clothArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_clothArray[4099] __asm__("_10CBaseScene$m_clothArray") = {
    0
};
#endif
/* .data 16396 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32784 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_stageArray[8204] __asm__("_10CBaseScene$m_stageArray") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_stageArray[4099] __asm__("_10CBaseScene$m_stageArray") = {
    0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_10CBaseScene[12] __asm__("_vt$10CBaseScene") = {
    { 0, 0, __tf10CBaseScene }, { 0, 0, sym____10CBaseScene },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__10CBaseScene },
    { 0, 0, RenderScene__10CBaseScenePUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, __pure_virtual }, { 0, 0, __pure_virtual }
};
#else
/* .rodata 96 B */
const u_int sym__vt_10CBaseScene[24] __asm__("_vt$10CBaseScene") = {
    0x00000000, (u_int)__tf10CBaseScene, 0x00000000, (u_int)sym____10CBaseScene,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__10CBaseScene,
    0x00000000, (u_int)RenderScene__10CBaseScenePUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)__pure_virtual, 0x00000000, (u_int)__pure_virtual
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 16 B */
const struct __dw2_vte sym__vt_7CCamera[2] __asm__("_vt$7CCamera") = {
    { 0, 0, __tf7CCamera }, { 0, 0, sym____7CCamera }
};
#else
/* .rodata 16 B */
const u_int sym__vt_7CCamera[4] __asm__("_vt$7CCamera") = {
    0x00000000, (u_int)__tf7CCamera, 0x00000000, (u_int)sym____7CCamera
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_pData[2] __asm__("_10CBaseScene$m_pData") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_pData[1] __asm__("_10CBaseScene$m_pData") = {
    0
};
#endif
/* .sdata 4 B */
u_int sym__10CBaseScene_m_pOpeningInfo[1] __asm__("_10CBaseScene$m_pOpeningInfo") = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_pLocus[2] __asm__("_10CBaseScene$m_pLocus") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_pLocus[1] __asm__("_10CBaseScene$m_pLocus") = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_pEffect2D[2] __asm__("_10CBaseScene$m_pEffect2D") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_pEffect2D[1] __asm__("_10CBaseScene$m_pEffect2D") = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_pEffect3D[2] __asm__("_10CBaseScene$m_pEffect3D") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_pEffect3D[1] __asm__("_10CBaseScene$m_pEffect3D") = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_pLightMotion[2] __asm__("_10CBaseScene$m_pLightMotion") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_pLightMotion[1] __asm__("_10CBaseScene$m_pLightMotion") = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__10CBaseScene_m_pCameraMotion[2] __asm__("_10CBaseScene$m_pCameraMotion") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__10CBaseScene_m_pCameraMotion[1] __asm__("_10CBaseScene$m_pCameraMotion") = {
    0
};
#endif
/* .sbss 4 B, size from next symbol */
static u_char ALPHA_RSQRT3[4];
#if DW2_REGION == DW2_REGION_FR
/* 0x3dec20 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dec20[] = "16CCollisionObject";
/* 0x3dec38 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dec38[] = "10CSdfReader";
/* 0x3e7a28 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a28[5] = "\200\200\200\177";
/* 0x3e7a38 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a38[5] = "\200\200\200\177";
/* 0x3e7a68 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a68[5] = "\200\200\200\177";
/* 0x3e7a70 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a70[5] = "\200\200\200\177";
/* 0x3e7a90 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7a90[1] = { 0x7f808080 };
#elif DW2_REGION == DW2_REGION_DE
/* 0x3dea50 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dea50[] = "16CCollisionObject";
/* 0x3dea68 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dea68[] = "10CSdfReader";
/* 0x3e7848 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7848[5] = "\200\200\200\177";
/* 0x3e7858 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7858[5] = "\200\200\200\177";
/* 0x3e7888 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7888[5] = "\200\200\200\177";
/* 0x3e7890 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7890[5] = "\200\200\200\177";
/* 0x3e78b0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e78b0[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3dd460 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd460[] = "16CCollisionObject";
/* 0x3dd478 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd478[] = "10CSdfReader";
/* 0x3e6290 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6290[5] = "\200\200\200\177";
/* 0x3e62a0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e62a0[5] = "\200\200\200\177";
/* 0x3e62d0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e62d0[5] = "\200\200\200\177";
/* 0x3e62d8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e62d8[5] = "\200\200\200\177";
/* 0x3e62f8 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e62f8[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_US
/* 0x3d9b20 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9b20[] = "16CCollisionObject";
/* 0x3d9b38 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9b38[] = "10CSdfReader";
/* 0x3e28d0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e28d0[5] = "\200\200\200\177";
/* 0x3e28e0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e28e0[5] = "\200\200\200\177";
/* 0x3e2910 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2910[5] = "\200\200\200\177";
/* 0x3e2918 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2918[5] = "\200\200\200\177";
/* 0x3e2938 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e2938[1] = { 0x7f808080 };
#else
/* 0x3b3630 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3630[] = "16CCollisionObject";
/* 0x3b3648 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3648[] = "10CSdfReader";
/* 0x3bc810 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc810[5] = "\200\200\200\177";
/* 0x3bc820 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc820[5] = "\200\200\200\177";
/* 0x3bc850 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc850[5] = "\200\200\200\177";
/* 0x3bc858 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc858[5] = "\200\200\200\177";
/* 0x3bc878 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3bc878[1] = { 0x7f808080 };
#endif
