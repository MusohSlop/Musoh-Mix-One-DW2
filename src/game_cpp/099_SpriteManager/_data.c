/* Data of 099_SpriteManager.h (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char AddChunkAlphaPacket__9CEffect2DPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__9CEffect2DPUiP15CTextureManager[];
extern u_char AddChunkShadowPacket__8CBaseObjPUiPA3_f[];
extern u_char ClipTest__8CBaseObjR7CMatrix[];
extern u_char Update__9CEffect2D[];
extern u_char __tf9CEffect2D[];
extern u_char sym____9CEffect2D[] __asm__("_$_9CEffect2D");

extern const u_int sym__vt_9CEffect2D[14] __asm__("_vt$9CEffect2D");

/* .rodata 56 B */
const u_int sym__vt_9CEffect2D[14] __asm__("_vt$9CEffect2D") = {
    0x00000000, (u_int)__tf9CEffect2D, 0x00000000, (u_int)sym____9CEffect2D,
    0x00000000, (u_int)Update__9CEffect2D, 0x00000000, (u_int)AddChunkNormalPacket__9CEffect2DPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__9CEffect2DPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__8CBaseObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix
};
#if DW2_REGION >= DW2_REGION_US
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
