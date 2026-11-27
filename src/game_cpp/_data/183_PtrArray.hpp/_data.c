/* Data of 183_PtrArray.hpp (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char AddTextureFromDIB__15CTextureManagerPCc[];
extern u_char AddTextureFromFTX__15CTextureManagerPUI80[];
extern u_char Clear__15CTextureManager[];
extern u_char Init__15CTextureManagerii[];
extern u_char __tf15CTextureManager[];
extern u_char sym____15CTextureManager[] __asm__("_$_15CTextureManager");

extern const u_int sym__vt_15CTextureManager[12] __asm__("_vt$15CTextureManager");

/* .rodata 48 B */
const u_int sym__vt_15CTextureManager[12] __asm__("_vt$15CTextureManager") = {
    0x00000000, (u_int)__tf15CTextureManager, 0x00000000, (u_int)sym____15CTextureManager,
    0x00000000, (u_int)Init__15CTextureManagerii, 0x00000000, (u_int)Clear__15CTextureManager,
    0x00000000, (u_int)AddTextureFromFTX__15CTextureManagerPUI80, 0x00000000, (u_int)AddTextureFromDIB__15CTextureManagerPCc
};
/* __ti15CTextureManager (.sbss, 8 B): emitted by the compiler (C++ type_info node or exception frame table) */
#if DW2_REGION >= DW2_REGION_US
/* 0x3dd7b0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd7b0[] = "Q22FU5CFile";
/* 0x3dd7c0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd7c0[] = "10CSdfReader";
/* 0x3dd880 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd880[] = "Q22FU5CFile";
/* 0x3dd950 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd950[] = "Q22FU5CFile";
/* 0x3dd998 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd998[] = "7CCamera";
#else
/* 0x3b72c0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b72c0[] = "Q22FU5CFile";
/* 0x3b72d0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b72d0[] = "10CSdfReader";
/* 0x3b7390 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b7390[] = "Q22FU5CFile";
/* 0x3b7460 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b7460[] = "Q22FU5CFile";
/* 0x3b74a8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b74a8[] = "7CCamera";
#endif
