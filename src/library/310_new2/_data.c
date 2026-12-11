/* Data of 310_new2.cc (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
#if DW2_REGION == DW2_REGION_FR
 *   _GLOBAL_$F$__builtin_delete.._.._src_gcc_cp_new2.ccX9mo0N+0xc: pointer 0x3e515c into anonymous .gcc_except_table
#elif DW2_REGION == DW2_REGION_DE
 *   _GLOBAL_$F$__builtin_delete.._.._src_gcc_cp_new2.ccX9mo0N+0xc: pointer 0x3e4f5c into anonymous .gcc_except_table
#elif DW2_REGION >= DW2_REGION_EU
 *   _GLOBAL_$F$__builtin_delete.._.._src_gcc_cp_new2.ccX9mo0N+0xc: pointer 0x3e395c into anonymous .gcc_except_table
#elif DW2_REGION >= DW2_REGION_US
 *   _GLOBAL_$F$__builtin_delete.._.._src_gcc_cp_new2.ccX9mo0N+0xc: pointer 0x3e005c into anonymous .gcc_except_table
#else
 *   _GLOBAL_$F$__builtin_delete.._.._src_gcc_cp_new2.ccX9mo0N+0xc: pointer 0x3b9b5c into anonymous .gcc_except_table
#endif
 */

extern u_char __builtin_delete[];

extern u_int sym__GLOBAL__F___builtin_delete______src_gcc_cp_new2_ccX9mo0N[18] __asm__("_GLOBAL_$F$__builtin_delete.._.._src_gcc_cp_new2.ccX9mo0N");

/* .data 72 B, size from next symbol */
u_int sym__GLOBAL__F___builtin_delete______src_gcc_cp_new2_ccX9mo0N[18] __asm__("_GLOBAL_$F$__builtin_delete.._.._src_gcc_cp_new2.ccX9mo0N") = {
#if DW2_REGION == DW2_REGION_FR
    0x00000018, 0x00000000, 0x00686501, 0x003e515c,
#elif DW2_REGION == DW2_REGION_DE
    0x00000018, 0x00000000, 0x00686501, 0x003e4f5c,
#elif DW2_REGION >= DW2_REGION_EU
    0x00000018, 0x00000000, 0x00686501, 0x003e395c,
#elif DW2_REGION >= DW2_REGION_US
    0x00000018, 0x00000000, 0x00686501, 0x003e005c,
#else
    0x00000018, 0x00000000, 0x00686501, 0x003b9b5c,
#endif
    0x0c407801, 0x4009001d, 0x0000001f, 0x00000024,
    0x00000020, (u_int)__builtin_delete, 0x00000078, 0x00000404,
    0x04200e00, 0x00000004, 0x04024005, 0x00000008,
    0x00000490
};
/* __EXCEPTION_TABLE__ (.data, 72 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* __FRAME_BEGIN__ (.data, 72 B): emitted by the compiler (C++ type_info node or exception frame table) */
