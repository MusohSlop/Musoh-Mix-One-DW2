/* Data of 149_EulerClothObj.h (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py's vtable entry */
#endif

extern u_char __pure_virtual[];
extern u_char __tf17CEulerInteraction[];
extern u_char sym____17CEulerInteraction[] __asm__("_$_17CEulerInteraction");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_17CEulerInteraction[3] __asm__("_vt$17CEulerInteraction");
#else
extern const u_int sym__vt_17CEulerInteraction[6] __asm__("_vt$17CEulerInteraction");
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 24 B */
const struct __dw2_vte sym__vt_17CEulerInteraction[3] __asm__("_vt$17CEulerInteraction") = {
    { 0, 0, __tf17CEulerInteraction }, { 0, 0, sym____17CEulerInteraction },
    { 0, 0, __pure_virtual }
};
#else
/* .rodata 24 B */
const u_int sym__vt_17CEulerInteraction[6] __asm__("_vt$17CEulerInteraction") = {
    0x00000000, (u_int)__tf17CEulerInteraction, 0x00000000, (u_int)sym____17CEulerInteraction,
    0x00000000, (u_int)__pure_virtual
};
#endif
/* __ti23CEulerSpringInteraction (.bss, 12 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* __ti23CEulerGlobalInteraction (.bss, 12 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* __ti14CEulerClothObj (.bss, 12 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* __ti28CEulerFixedNormalInteraction (.bss, 12 B): emitted by the compiler (C++ type_info node or exception frame table) */
#if DW2_REGION == DW2_REGION_FR
/* 0x3e1938 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1938[] = "bad_alloc";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e1768 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e1768[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e0178 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0178[] = "bad_alloc";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3dc838 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dc838[] = "bad_alloc";
#else
/* 0x3b6348 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6348[] = "bad_alloc";
#endif
