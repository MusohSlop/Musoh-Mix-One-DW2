/* Data of 313_new2.cc (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
#if DW2_REGION == DW2_REGION_FR
 *   _GLOBAL_$F$__builtin_vec_new.._.._src_gcc_cp_new2.ccZfRang+0xc: pointer 0x3e5210 into anonymous .gcc_except_table
#elif DW2_REGION == DW2_REGION_DE
 *   _GLOBAL_$F$__builtin_vec_new.._.._src_gcc_cp_new2.ccZfRang+0xc: pointer 0x3e5010 into anonymous .gcc_except_table
#elif DW2_REGION >= DW2_REGION_EU
 *   _GLOBAL_$F$__builtin_vec_new.._.._src_gcc_cp_new2.ccZfRang+0xc: pointer 0x3e3a10 into anonymous .gcc_except_table
#elif DW2_REGION >= DW2_REGION_US
 *   _GLOBAL_$F$__builtin_vec_new.._.._src_gcc_cp_new2.ccZfRang+0xc: pointer 0x3e0110 into anonymous .gcc_except_table
#else
 *   _GLOBAL_$F$__builtin_vec_new.._.._src_gcc_cp_new2.ccZfRang+0xc: pointer 0x3b9c10 into anonymous .gcc_except_table
#endif
 */

extern u_char __builtin_vec_new[];

extern u_int sym__GLOBAL__F___builtin_vec_new______src_gcc_cp_new2_ccZfRang[18] __asm__("_GLOBAL_$F$__builtin_vec_new.._.._src_gcc_cp_new2.ccZfRang");

/* .data 72 B, size from next symbol */
u_int sym__GLOBAL__F___builtin_vec_new______src_gcc_cp_new2_ccZfRang[18] __asm__("_GLOBAL_$F$__builtin_vec_new.._.._src_gcc_cp_new2.ccZfRang") = {
#if DW2_REGION == DW2_REGION_FR
    0x00000018, 0x00000000, 0x00686501, 0x003e5210,
#elif DW2_REGION == DW2_REGION_DE
    0x00000018, 0x00000000, 0x00686501, 0x003e5010,
#elif DW2_REGION >= DW2_REGION_EU
    0x00000018, 0x00000000, 0x00686501, 0x003e3a10,
#elif DW2_REGION >= DW2_REGION_US
    0x00000018, 0x00000000, 0x00686501, 0x003e0110,
#else
    0x00000018, 0x00000000, 0x00686501, 0x003b9c10,
#endif
    0x0c407801, 0x4009001d, 0x0000001f, 0x00000024,
    0x00000020, (u_int)__builtin_vec_new, 0x00000074, 0x00000404,
    0x04300e00, 0x00000004, 0x04024005, 0x00000008,
    0x00000490
};
/* __EXCEPTION_TABLE__ (.data, 72 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* __FRAME_BEGIN__ (.data, 72 B): emitted by the compiler (C++ type_info node or exception frame table) */
