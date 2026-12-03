/* Data of 141_ClothObj.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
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
extern u_char CheckConsistencyInInitialState__24CCylinderCollisionObjectR7CVector[];
extern u_char ClipTest__8CBaseObjR7CMatrix[];
extern u_char CollideWithParticle__24CCylinderCollisionObjectR7CVectorT1T1f[];
extern u_char CorrectScale__24CCylinderCollisionObjectf[];
extern u_char GetScale__C16CCollisionObjectUi[];
extern u_char GetScale__C24CCylinderCollisionObjectUi[];
extern u_char Update__9CClothObj[];
extern u_char __pure_virtual[];
extern u_char __tf16CCollisionObject[];
extern u_char __tf24CCylinderCollisionObject[];
extern u_char __tf9CClothObj[];
extern u_char sym____16CCollisionObject[] __asm__("_$_16CCollisionObject");
extern u_char sym____24CCylinderCollisionObject[] __asm__("_$_24CCylinderCollisionObject");
extern u_char sym____9CClothObj[] __asm__("_$_9CClothObj");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_9CClothObj[8] __asm__("_vt$9CClothObj");
#else
extern const u_int sym__vt_9CClothObj[16] __asm__("_vt$9CClothObj");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_24CCylinderCollisionObject[6] __asm__("_vt$24CCylinderCollisionObject");
#else
extern const u_int sym__vt_24CCylinderCollisionObject[12] __asm__("_vt$24CCylinderCollisionObject");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_16CCollisionObject[6] __asm__("_vt$16CCollisionObject");
#else
extern const u_int sym__vt_16CCollisionObject[12] __asm__("_vt$16CCollisionObject");
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 64 B */
const struct __dw2_vte sym__vt_9CClothObj[8] __asm__("_vt$9CClothObj") = {
    { 0, 0, __tf9CClothObj }, { 0, 0, sym____9CClothObj },
    { 0, 0, Update__9CClothObj }, { 0, 0, AddChunkNormalPacket__9CClothObjPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__9CClothObjPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__9CClothObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }, { 0, 0, __pure_virtual }
};
#else
/* .rodata 64 B */
const u_int sym__vt_9CClothObj[16] __asm__("_vt$9CClothObj") = {
    0x00000000, (u_int)__tf9CClothObj, 0x00000000, (u_int)sym____9CClothObj,
    0x00000000, (u_int)Update__9CClothObj, 0x00000000, (u_int)AddChunkNormalPacket__9CClothObjPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__9CClothObjPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__9CClothObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix, 0x00000000, (u_int)__pure_virtual
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 48 B */
const struct __dw2_vte sym__vt_24CCylinderCollisionObject[6] __asm__("_vt$24CCylinderCollisionObject") = {
    { 0, 0, __tf24CCylinderCollisionObject }, { 0, 0, sym____24CCylinderCollisionObject },
    { 0, 0, GetScale__C24CCylinderCollisionObjectUi }, { 0, 0, CheckConsistencyInInitialState__24CCylinderCollisionObjectR7CVector },
    { 0, 0, CollideWithParticle__24CCylinderCollisionObjectR7CVectorT1T1f }, { 0, 0, CorrectScale__24CCylinderCollisionObjectf }
};
#else
/* .rodata 48 B */
const u_int sym__vt_24CCylinderCollisionObject[12] __asm__("_vt$24CCylinderCollisionObject") = {
    0x00000000, (u_int)__tf24CCylinderCollisionObject, 0x00000000, (u_int)sym____24CCylinderCollisionObject,
    0x00000000, (u_int)GetScale__C24CCylinderCollisionObjectUi, 0x00000000, (u_int)CheckConsistencyInInitialState__24CCylinderCollisionObjectR7CVector,
    0x00000000, (u_int)CollideWithParticle__24CCylinderCollisionObjectR7CVectorT1T1f, 0x00000000, (u_int)CorrectScale__24CCylinderCollisionObjectf
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 48 B */
const struct __dw2_vte sym__vt_16CCollisionObject[6] __asm__("_vt$16CCollisionObject") = {
    { 0, 0, __tf16CCollisionObject }, { 0, 0, sym____16CCollisionObject },
    { 0, 0, GetScale__C16CCollisionObjectUi }, { 0, 0, __pure_virtual },
    { 0, 0, __pure_virtual }, { 0, 0, __pure_virtual }
};
#else
/* .rodata 48 B */
const u_int sym__vt_16CCollisionObject[12] __asm__("_vt$16CCollisionObject") = {
    0x00000000, (u_int)__tf16CCollisionObject, 0x00000000, (u_int)sym____16CCollisionObject,
    0x00000000, (u_int)GetScale__C16CCollisionObjectUi, 0x00000000, (u_int)__pure_virtual,
    0x00000000, (u_int)__pure_virtual, 0x00000000, (u_int)__pure_virtual
};
#endif
#if DW2_REGION == DW2_REGION_FR
/* 0x3e17d0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e17d0[] = "Q22FU5CFile";
/* 0x3e17e0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e17e0[] = "bad_alloc";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e1600 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1600[] = "Q22FU5CFile";
/* 0x3e1610 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1610[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e0010 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0010[] = "Q22FU5CFile";
/* 0x3e0020 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0020[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3dc6d0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc6d0[] = "Q22FU5CFile";
/* 0x3dc6e0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc6e0[] = "bad_alloc";
#else
/* 0x3b61e0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b61e0[] = "Q22FU5CFile";
/* 0x3b61f0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b61f0[] = "bad_alloc";
#endif
