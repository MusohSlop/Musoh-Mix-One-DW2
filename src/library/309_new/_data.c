/* Data of 309_new.cc (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char __nw__FUiPv[];
extern u_char __tf9bad_alloc[];
extern u_char __vn__FUiPv[];
extern u_char set_new_handler__FPFv_v[];
extern u_char sym____9bad_alloc[] __asm__("_$_9bad_alloc");
extern u_char what__C9bad_alloc[];

extern u_int __new_handler[];
extern u_int sym__GLOBAL__F_nothrow[40] __asm__("_GLOBAL_$F$nothrow");
extern const u_char nothrow[];
extern const u_int sym__vt_9bad_alloc[6] __asm__("_vt$9bad_alloc");

/* .data 4 B */
u_int __new_handler[] = {
    0x00000000
};
/* .data 160 B, size from next symbol */
u_int sym__GLOBAL__F_nothrow[40] __asm__("_GLOBAL_$F$nothrow") = {
    0x00000010, 0x00000000, 0x78010001, 0x001d0c40,
    0x001f4009, 0x0000000c, 0x00000018, (u_int)set_new_handler__FPFv_v,
    0x00000010, 0x0000000c, 0x00000028, (u_int)__vn__FUiPv,
    0x00000008, 0x0000000c, 0x00000038, (u_int)__nw__FUiPv,
    0x00000008, 0x0000000c, 0x00000048, (u_int)what__C9bad_alloc,
    0x0000000c, 0x00000024, 0x00000058, (u_int)__tf9bad_alloc,
    0x00000050, 0x00000404, 0x04200e00, 0x00000008,
    0x10040490, 0x05000000, 0x00000240, 0x0000001c,
    0x00000080, (u_int)sym____9bad_alloc, 0x00000030, 0x00000804,
    0x04100e00, 0x00000008, 0x00024005
};
/* __FRAME_BEGIN__ (.data, 160 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* .rodata 1 B */
const u_char nothrow[] = {
    0x00
};
/* .rodata 24 B */
const u_int sym__vt_9bad_alloc[6] __asm__("_vt$9bad_alloc") = {
    0x00000000, (u_int)__tf9bad_alloc, 0x00000000, (u_int)sym____9bad_alloc,
    0x00000000, (u_int)what__C9bad_alloc
};
/* __ti9bad_alloc (.bss, 12 B): emitted by the compiler (C++ type_info node or exception frame table) */
#if DW2_REGION == DW2_REGION_FR
/* 0x3e46a0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e46a0[] = "bad_alloc";
/* 0x3e46b0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e46b0[] = "bad_alloc";
/* 0x3e46c0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e46c0[] = "bad_alloc";
/* 0x3e46d0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e46d0[] = "bad_alloc";
/* 0x3e46e0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e46e0[] = "bad_alloc";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e44d0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e44d0[] = "bad_alloc";
/* 0x3e44e0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e44e0[] = "bad_alloc";
/* 0x3e44f0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e44f0[] = "bad_alloc";
/* 0x3e4500 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e4500[] = "bad_alloc";
/* 0x3e4510 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e4510[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e2ee0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2ee0[] = "bad_alloc";
/* 0x3e2ef0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2ef0[] = "bad_alloc";
/* 0x3e2f00 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2f00[] = "bad_alloc";
/* 0x3e2f10 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2f10[] = "bad_alloc";
/* 0x3e2f20 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2f20[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3df5a0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df5a0[] = "bad_alloc";
/* 0x3df5b0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df5b0[] = "bad_alloc";
/* 0x3df5c0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df5c0[] = "bad_alloc";
/* 0x3df5d0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df5d0[] = "bad_alloc";
/* 0x3df5e0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df5e0[] = "bad_alloc";
#else
/* 0x3b90b0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b90b0[] = "bad_alloc";
/* 0x3b90c0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b90c0[] = "bad_alloc";
/* 0x3b90d0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b90d0[] = "bad_alloc";
/* 0x3b90e0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b90e0[] = "bad_alloc";
/* 0x3b90f0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b90f0[] = "bad_alloc";
#endif
