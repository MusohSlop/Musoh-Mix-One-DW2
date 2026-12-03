/* Data of 183_PtrArray.hpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py's vtable entry */
#endif

extern u_char AddTextureFromDIB__15CTextureManagerPCc[];
extern u_char AddTextureFromFTX__15CTextureManagerPUI80[];
extern u_char Clear__15CTextureManager[];
extern u_char Init__15CTextureManagerii[];
extern u_char __tf15CTextureManager[];
extern u_char sym____15CTextureManager[] __asm__("_$_15CTextureManager");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_15CTextureManager[6] __asm__("_vt$15CTextureManager");
#else
extern const u_int sym__vt_15CTextureManager[12] __asm__("_vt$15CTextureManager");
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 48 B */
const struct __dw2_vte sym__vt_15CTextureManager[6] __asm__("_vt$15CTextureManager") = {
    { 0, 0, __tf15CTextureManager }, { 0, 0, sym____15CTextureManager },
    { 0, 0, Init__15CTextureManagerii }, { 0, 0, Clear__15CTextureManager },
    { 0, 0, AddTextureFromFTX__15CTextureManagerPUI80 }, { 0, 0, AddTextureFromDIB__15CTextureManagerPCc }
};
#else
/* .rodata 48 B */
const u_int sym__vt_15CTextureManager[12] __asm__("_vt$15CTextureManager") = {
    0x00000000, (u_int)__tf15CTextureManager, 0x00000000, (u_int)sym____15CTextureManager,
    0x00000000, (u_int)Init__15CTextureManagerii, 0x00000000, (u_int)Clear__15CTextureManager,
    0x00000000, (u_int)AddTextureFromFTX__15CTextureManagerPUI80, 0x00000000, (u_int)AddTextureFromDIB__15CTextureManagerPCc
};
#endif
/* __ti15CTextureManager (.sbss, 8 B): emitted by the compiler (C++ type_info node or exception frame table) */
#if DW2_REGION == DW2_REGION_FR
/* 0x3e28b0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e28b0[] = "Q22FU5CFile";
/* 0x3e28c0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e28c0[] = "10CSdfReader";
/* 0x3e2980 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2980[] = "Q22FU5CFile";
/* 0x3e2a50 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2a50[] = "Q22FU5CFile";
/* 0x3e2a98 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2a98[] = "7CCamera";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e26e0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e26e0[] = "Q22FU5CFile";
/* 0x3e26f0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e26f0[] = "10CSdfReader";
/* 0x3e27b0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e27b0[] = "Q22FU5CFile";
/* 0x3e2880 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2880[] = "Q22FU5CFile";
/* 0x3e28c8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e28c8[] = "7CCamera";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e10f0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e10f0[] = "Q22FU5CFile";
/* 0x3e1100 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1100[] = "10CSdfReader";
/* 0x3e11c0 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e11c0[] = "Q22FU5CFile";
/* 0x3e1290 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1290[] = "Q22FU5CFile";
/* 0x3e12d8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e12d8[] = "7CCamera";
#elif DW2_REGION >= DW2_REGION_US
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
