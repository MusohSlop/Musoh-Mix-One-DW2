/* Data of 116_SpriteManager.h (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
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
extern u_char Finish__8CScene04[];
extern u_char Init__8CScene04RC13_SOpeningInfo[];
extern u_char ReadFromSDF__13CSceneManagerPCc[];
extern u_char RenderScene__10CBaseScenePUi[];
extern u_char SetDisplayInfo__13CSceneManageriiiiffs[];
extern u_char Update__8CScene04[];
extern u_char __tf8CScene04[];
extern u_char sym____8CScene04[] __asm__("_$_8CScene04");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene04[12] __asm__("_vt$8CScene04");
#else
extern const u_int sym__vt_8CScene04[24] __asm__("_vt$8CScene04");
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene04[12] __asm__("_vt$8CScene04") = {
    { 0, 0, __tf8CScene04 }, { 0, 0, sym____8CScene04 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene04 },
    { 0, 0, RenderScene__10CBaseScenePUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene04RC13_SOpeningInfo }, { 0, 0, Finish__8CScene04 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene04[24] __asm__("_vt$8CScene04") = {
    0x00000000, (u_int)__tf8CScene04, 0x00000000, (u_int)sym____8CScene04,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene04,
    0x00000000, (u_int)RenderScene__10CBaseScenePUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene04RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene04
};
#endif
#if DW2_REGION == DW2_REGION_FR
/* 0x3df9a8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df9a8[] = "17CEulerInteraction";
/* 0x3df9d0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df9d0[] = "16CCollisionObject";
/* 0x3df9e8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df9e8[] = "10CSdfReader";
/* 0x3df9f8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df9f8[] = "7CCamera";
/* 0x3dfa08 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfa08[] = "bad_alloc";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3df7d8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df7d8[] = "17CEulerInteraction";
/* 0x3df800 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df800[] = "16CCollisionObject";
/* 0x3df818 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df818[] = "10CSdfReader";
/* 0x3df828 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df828[] = "7CCamera";
/* 0x3df838 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df838[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3de1e8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de1e8[] = "17CEulerInteraction";
/* 0x3de210 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de210[] = "16CCollisionObject";
/* 0x3de228 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de228[] = "10CSdfReader";
/* 0x3de238 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de238[] = "7CCamera";
/* 0x3de248 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de248[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3da8a8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da8a8[] = "17CEulerInteraction";
/* 0x3da8d0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da8d0[] = "16CCollisionObject";
/* 0x3da8e8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da8e8[] = "10CSdfReader";
/* 0x3da8f8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da8f8[] = "7CCamera";
/* 0x3da908 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da908[] = "bad_alloc";
#else
/* 0x3b43b8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b43b8[] = "17CEulerInteraction";
/* 0x3b43e0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b43e0[] = "16CCollisionObject";
/* 0x3b43f8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b43f8[] = "10CSdfReader";
/* 0x3b4408 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4408[] = "7CCamera";
/* 0x3b4418 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4418[] = "bad_alloc";
#endif
