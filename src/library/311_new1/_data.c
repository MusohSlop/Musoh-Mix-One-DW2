/* Data of 311_new1.cc (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
#if DW2_REGION == DW2_REGION_FR
 *   _GLOBAL_$F$__builtin_new.._.._src_gcc_cp_new1.cca1HSDT+0xc: pointer 0x3e5194 into anonymous .gcc_except_table
#elif DW2_REGION == DW2_REGION_DE
 *   _GLOBAL_$F$__builtin_new.._.._src_gcc_cp_new1.cca1HSDT+0xc: pointer 0x3e4f94 into anonymous .gcc_except_table
#elif DW2_REGION >= DW2_REGION_EU
 *   _GLOBAL_$F$__builtin_new.._.._src_gcc_cp_new1.cca1HSDT+0xc: pointer 0x3e3994 into anonymous .gcc_except_table
#elif DW2_REGION >= DW2_REGION_US
 *   _GLOBAL_$F$__builtin_new.._.._src_gcc_cp_new1.cca1HSDT+0xc: pointer 0x3e0094 into anonymous .gcc_except_table
#else
 *   _GLOBAL_$F$__builtin_new.._.._src_gcc_cp_new1.cca1HSDT+0xc: pointer 0x3b9b94 into anonymous .gcc_except_table
#endif
 */

extern u_char __builtin_new[];

extern u_int sym__GLOBAL__F___builtin_new______src_gcc_cp_new1_cca1HSDT[20] __asm__("_GLOBAL_$F$__builtin_new.._.._src_gcc_cp_new1.cca1HSDT");

/* .data 80 B, size from next symbol */
u_int sym__GLOBAL__F___builtin_new______src_gcc_cp_new1_cca1HSDT[20] __asm__("_GLOBAL_$F$__builtin_new.._.._src_gcc_cp_new1.cca1HSDT") = {
#if DW2_REGION == DW2_REGION_FR
    0x00000018, 0x00000000, 0x00686501, 0x003e5194,
#elif DW2_REGION == DW2_REGION_DE
    0x00000018, 0x00000000, 0x00686501, 0x003e4f94,
#elif DW2_REGION >= DW2_REGION_EU
    0x00000018, 0x00000000, 0x00686501, 0x003e3994,
#elif DW2_REGION >= DW2_REGION_US
    0x00000018, 0x00000000, 0x00686501, 0x003e0094,
#else
    0x00000018, 0x00000000, 0x00686501, 0x003b9b94,
#endif
    0x0c407801, 0x4009001d, 0x0000001f, 0x0000002c,
    0x00000020, (u_int)__builtin_new, 0x00000128, 0x00000404,
    0x04500e00, 0x00000004, 0x08040690, 0x05000000,
    0x08040240, 0x91000000, 0x00000004
};
/* __EXCEPTION_TABLE__ (.data, 80 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* __FRAME_BEGIN__ (.data, 80 B): emitted by the compiler (C++ type_info node or exception frame table) */
