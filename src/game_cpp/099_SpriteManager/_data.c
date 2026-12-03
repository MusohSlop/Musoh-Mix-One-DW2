/* Data of 099_SpriteManager.h (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py's vtable entry */
#endif

extern u_char AddChunkAlphaPacket__9CEffect2DPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__9CEffect2DPUiP15CTextureManager[];
extern u_char AddChunkShadowPacket__8CBaseObjPUiPA3_f[];
extern u_char ClipTest__8CBaseObjR7CMatrix[];
extern u_char Update__9CEffect2D[];
extern u_char __tf9CEffect2D[];
extern u_char sym____9CEffect2D[] __asm__("_$_9CEffect2D");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_9CEffect2D[7] __asm__("_vt$9CEffect2D");
#else
extern const u_int sym__vt_9CEffect2D[14] __asm__("_vt$9CEffect2D");
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 56 B */
const struct __dw2_vte sym__vt_9CEffect2D[7] __asm__("_vt$9CEffect2D") = {
    { 0, 0, __tf9CEffect2D }, { 0, 0, sym____9CEffect2D },
    { 0, 0, Update__9CEffect2D }, { 0, 0, AddChunkNormalPacket__9CEffect2DPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__9CEffect2DPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__8CBaseObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }
};
#else
/* .rodata 56 B */
const u_int sym__vt_9CEffect2D[14] __asm__("_vt$9CEffect2D") = {
    0x00000000, (u_int)__tf9CEffect2D, 0x00000000, (u_int)sym____9CEffect2D,
    0x00000000, (u_int)Update__9CEffect2D, 0x00000000, (u_int)AddChunkNormalPacket__9CEffect2DPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__9CEffect2DPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__8CBaseObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix
};
#endif
#if DW2_REGION == DW2_REGION_FR
/* 0x3dee40 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dee40[] = "10CSdfReader";
/* 0x3dee50 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dee50[] = "7CCamera";
/* 0x3dee70 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dee70[] = "bad_alloc";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3dec70 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dec70[] = "10CSdfReader";
/* 0x3dec80 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dec80[] = "7CCamera";
/* 0x3deca0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deca0[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3dd680 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd680[] = "10CSdfReader";
/* 0x3dd690 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd690[] = "7CCamera";
/* 0x3dd6b0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd6b0[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3d9d40 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9d40[] = "10CSdfReader";
/* 0x3d9d50 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9d50[] = "7CCamera";
/* 0x3d9d70 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9d70[] = "bad_alloc";
#else
/* 0x3b3850 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3850[] = "10CSdfReader";
/* 0x3b3860 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3860[] = "7CCamera";
/* 0x3b3880 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3880[] = "bad_alloc";
#endif
