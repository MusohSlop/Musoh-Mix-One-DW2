/* Data of 146_EulerClothObj.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py's vtable entry */
#endif

extern u_char AddChunkAlphaPacket__9CClothObjPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__9CClothObjPUiP15CTextureManager[];
extern u_char AddChunkShadowPacket__9CClothObjPUiPA3_f[];
extern u_char Calculate__23CEulerGlobalInteractionR14CEulerClothObj[];
extern u_char Calculate__23CEulerSpringInteractionR14CEulerClothObj[];
extern u_char Calculate__28CEulerFixedNormalInteractionR14CEulerClothObj[];
extern u_char ClipTest__8CBaseObjR7CMatrix[];
extern u_char Tick__14CEulerClothObjf[];
extern u_char Update__9CClothObj[];
extern u_char __tf14CEulerClothObj[];
extern u_char __tf23CEulerGlobalInteraction[];
extern u_char __tf23CEulerSpringInteraction[];
extern u_char __tf28CEulerFixedNormalInteraction[];
extern u_char sym____14CEulerClothObj[] __asm__("_$_14CEulerClothObj");
extern u_char sym____23CEulerGlobalInteraction[] __asm__("_$_23CEulerGlobalInteraction");
extern u_char sym____23CEulerSpringInteraction[] __asm__("_$_23CEulerSpringInteraction");
extern u_char sym____28CEulerFixedNormalInteraction[] __asm__("_$_28CEulerFixedNormalInteraction");

extern u_int sym__23CEulerGlobalInteraction_s_vecWorldWind[4] __asm__("_23CEulerGlobalInteraction$s_vecWorldWind");
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_28CEulerFixedNormalInteraction[3] __asm__("_vt$28CEulerFixedNormalInteraction");
#else
extern const u_int sym__vt_28CEulerFixedNormalInteraction[6] __asm__("_vt$28CEulerFixedNormalInteraction");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_23CEulerSpringInteraction[3] __asm__("_vt$23CEulerSpringInteraction");
#else
extern const u_int sym__vt_23CEulerSpringInteraction[6] __asm__("_vt$23CEulerSpringInteraction");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_23CEulerGlobalInteraction[3] __asm__("_vt$23CEulerGlobalInteraction");
#else
extern const u_int sym__vt_23CEulerGlobalInteraction[6] __asm__("_vt$23CEulerGlobalInteraction");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_14CEulerClothObj[8] __asm__("_vt$14CEulerClothObj");
#else
extern const u_int sym__vt_14CEulerClothObj[16] __asm__("_vt$14CEulerClothObj");
#endif
extern u_int sym__23CEulerGlobalInteraction_s_bUseWorldWind[1] __asm__("_23CEulerGlobalInteraction$s_bUseWorldWind");

/* .data 16 B */
u_int sym__23CEulerGlobalInteraction_s_vecWorldWind[4] __asm__("_23CEulerGlobalInteraction$s_vecWorldWind") = {
    0
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 24 B */
const struct __dw2_vte sym__vt_28CEulerFixedNormalInteraction[3] __asm__("_vt$28CEulerFixedNormalInteraction") = {
    { 0, 0, __tf28CEulerFixedNormalInteraction }, { 0, 0, sym____28CEulerFixedNormalInteraction },
    { 0, 0, Calculate__28CEulerFixedNormalInteractionR14CEulerClothObj }
};
#else
/* .rodata 24 B */
const u_int sym__vt_28CEulerFixedNormalInteraction[6] __asm__("_vt$28CEulerFixedNormalInteraction") = {
    0x00000000, (u_int)__tf28CEulerFixedNormalInteraction, 0x00000000, (u_int)sym____28CEulerFixedNormalInteraction,
    0x00000000, (u_int)Calculate__28CEulerFixedNormalInteractionR14CEulerClothObj
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 24 B */
const struct __dw2_vte sym__vt_23CEulerSpringInteraction[3] __asm__("_vt$23CEulerSpringInteraction") = {
    { 0, 0, __tf23CEulerSpringInteraction }, { 0, 0, sym____23CEulerSpringInteraction },
    { 0, 0, Calculate__23CEulerSpringInteractionR14CEulerClothObj }
};
#else
/* .rodata 24 B */
const u_int sym__vt_23CEulerSpringInteraction[6] __asm__("_vt$23CEulerSpringInteraction") = {
    0x00000000, (u_int)__tf23CEulerSpringInteraction, 0x00000000, (u_int)sym____23CEulerSpringInteraction,
    0x00000000, (u_int)Calculate__23CEulerSpringInteractionR14CEulerClothObj
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 24 B */
const struct __dw2_vte sym__vt_23CEulerGlobalInteraction[3] __asm__("_vt$23CEulerGlobalInteraction") = {
    { 0, 0, __tf23CEulerGlobalInteraction }, { 0, 0, sym____23CEulerGlobalInteraction },
    { 0, 0, Calculate__23CEulerGlobalInteractionR14CEulerClothObj }
};
#else
/* .rodata 24 B */
const u_int sym__vt_23CEulerGlobalInteraction[6] __asm__("_vt$23CEulerGlobalInteraction") = {
    0x00000000, (u_int)__tf23CEulerGlobalInteraction, 0x00000000, (u_int)sym____23CEulerGlobalInteraction,
    0x00000000, (u_int)Calculate__23CEulerGlobalInteractionR14CEulerClothObj
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 64 B */
const struct __dw2_vte sym__vt_14CEulerClothObj[8] __asm__("_vt$14CEulerClothObj") = {
    { 0, 0, __tf14CEulerClothObj }, { 0, 0, sym____14CEulerClothObj },
    { 0, 0, Update__9CClothObj }, { 0, 0, AddChunkNormalPacket__9CClothObjPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__9CClothObjPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__9CClothObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }, { 0, 0, Tick__14CEulerClothObjf }
};
#else
/* .rodata 64 B */
const u_int sym__vt_14CEulerClothObj[16] __asm__("_vt$14CEulerClothObj") = {
    0x00000000, (u_int)__tf14CEulerClothObj, 0x00000000, (u_int)sym____14CEulerClothObj,
    0x00000000, (u_int)Update__9CClothObj, 0x00000000, (u_int)AddChunkNormalPacket__9CClothObjPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__9CClothObjPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__9CClothObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix, 0x00000000, (u_int)Tick__14CEulerClothObjf
};
#endif
/* .sdata 4 B */
u_int sym__23CEulerGlobalInteraction_s_bUseWorldWind[1] __asm__("_23CEulerGlobalInteraction$s_bUseWorldWind") = {
    0
};
#if DW2_REGION == DW2_REGION_FR
/* 0x3e1908 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1908[] = "16CCollisionObject";
/* 0x3e7c20 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7c20[5] = "\200\200\200\177";
/* 0x3e7c28 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7c28[5] = "\200\200\200\177";
/* 0x3e7c30 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7c30[1] = { 0x7f808080 };
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e1738 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1738[] = "16CCollisionObject";
/* 0x3e7a40 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a40[5] = "\200\200\200\177";
/* 0x3e7a48 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a48[5] = "\200\200\200\177";
/* 0x3e7a50 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7a50[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e0148 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0148[] = "16CCollisionObject";
/* 0x3e6488 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6488[5] = "\200\200\200\177";
/* 0x3e6490 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6490[5] = "\200\200\200\177";
/* 0x3e6498 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e6498[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_US
/* 0x3dc808 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc808[] = "16CCollisionObject";
/* 0x3e2ac8 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2ac8[5] = "\200\200\200\177";
/* 0x3e2ad0 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2ad0[5] = "\200\200\200\177";
/* 0x3e2ad8 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e2ad8[1] = { 0x7f808080 };
#else
/* 0x3b6318 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6318[] = "16CCollisionObject";
/* 0x3bca08 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bca08[5] = "\200\200\200\177";
/* 0x3bca10 .sdata 5 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bca10[5] = "\200\200\200\177";
/* 0x3bca18 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3bca18[1] = { 0x7f808080 };
#endif
