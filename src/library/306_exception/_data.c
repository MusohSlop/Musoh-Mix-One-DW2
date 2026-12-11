/* Data of 306_exception.cc (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
#if DW2_REGION == DW2_REGION_FR
 *   _GLOBAL_$F$terminate__Fv+0xc: pointer 0x3e5100 into anonymous .gcc_except_table
#elif DW2_REGION == DW2_REGION_DE
 *   _GLOBAL_$F$terminate__Fv+0xc: pointer 0x3e4f00 into anonymous .gcc_except_table
#elif DW2_REGION >= DW2_REGION_EU
 *   _GLOBAL_$F$terminate__Fv+0xc: pointer 0x3e3900 into anonymous .gcc_except_table
#elif DW2_REGION >= DW2_REGION_US
 *   _GLOBAL_$F$terminate__Fv+0xc: pointer 0x3e0000 into anonymous .gcc_except_table
#else
 *   _GLOBAL_$F$terminate__Fv+0xc: pointer 0x3b9b00 into anonymous .gcc_except_table
#endif
 */

extern u_char __13bad_exception[];
extern u_char __9exception[];
extern u_char __check_eh_spec[];
extern u_char __cp_eh_info[];
extern u_char __cp_exception_info[];
extern u_char __cp_pop_exception[];
extern u_char __cp_push_exception[];
extern u_char __cplus_type_matcher[];
extern u_char __default_unexpected__Fv[];
extern u_char __eh_alloc[];
extern u_char __eh_free[];
extern u_char __start_cp_handler[];
extern u_char __tf13bad_exception[];
extern u_char __tf9exception[];
extern u_char __throw_bad_cast[];
extern u_char __throw_bad_typeid[];
extern u_char __uncatch_exception[];
extern u_char set_terminate__FPFv_v[];
extern u_char set_unexpected__FPFv_v[];
extern u_char sym____13bad_exception[] __asm__("_$_13bad_exception");
extern u_char sym____9exception[] __asm__("_$_9exception");
extern u_char terminate__Fv[];
extern u_char uncaught_exception__Fv[];
extern u_char unexpected__Fv[];
extern u_char what__C9exception[];

static u_int __unexpected_func[];
extern u_int sym__GLOBAL__F_terminate__Fv[231] __asm__("_GLOBAL_$F$terminate__Fv");
extern const u_int sym__vt_13bad_exception[6] __asm__("_vt$13bad_exception");
extern const u_int sym__vt_9exception[6] __asm__("_vt$9exception");

/* __EXCEPTION_TABLE__ (.data, 4 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* .data 4 B */
static u_int __unexpected_func[] = {
    (u_int)__default_unexpected__Fv
};
/* .data 924 B, size from next symbol */
u_int sym__GLOBAL__F_terminate__Fv[231] __asm__("_GLOBAL_$F$terminate__Fv") = {
#if DW2_REGION == DW2_REGION_FR
    0x00000018, 0x00000000, 0x00686501, 0x003e5100,
#elif DW2_REGION == DW2_REGION_DE
    0x00000018, 0x00000000, 0x00686501, 0x003e4f00,
#elif DW2_REGION >= DW2_REGION_EU
    0x00000018, 0x00000000, 0x00686501, 0x003e3900,
#elif DW2_REGION >= DW2_REGION_US
    0x00000018, 0x00000000, 0x00686501, 0x003e0000,
#else
    0x00000018, 0x00000000, 0x00686501, 0x003b9b00,
#endif
    0x0c407801, 0x4009001d, 0x0000001f, 0x0000001c,
    0x00000020, (u_int)terminate__Fv, 0x00000018, 0x00000804,
    0x04100e00, 0x00000008, 0x00024005, 0x0000001c,
    0x00000040, (u_int)__default_unexpected__Fv, 0x00000010, 0x00000404,
    0x04100e00, 0x00000004, 0x00024005, 0x0000000c,
    0x00000060, (u_int)set_terminate__FPFv_v, 0x00000010, 0x0000000c,
    0x00000070, (u_int)set_unexpected__FPFv_v, 0x00000010, 0x0000001c,
    0x00000080, (u_int)unexpected__Fv, 0x00000018, 0x00000804,
    0x04100e00, 0x00000008, 0x00024005, 0x0000001c,
    0x000000a0, (u_int)__cp_exception_info, 0x00000024, 0x00000404,
    0x04100e00, 0x00000004, 0x00024005, 0x0000001c,
    0x000000c0, (u_int)__cp_eh_info, 0x00000020, 0x00000404,
    0x04100e00, 0x00000004, 0x00024005, 0x0000001c,
    0x000000e0, (u_int)__start_cp_handler, 0x00000038, 0x00000404,
    0x04100e00, 0x00000004, 0x00024005, 0x0000001c,
    0x00000100, (u_int)__eh_alloc, 0x00000028, 0x00000404,
    0x04100e00, 0x00000004, 0x00024005, 0x0000001c,
    0x00000120, (u_int)__eh_free, 0x0000001c, 0x00000404,
    0x04100e00, 0x00000004, 0x00024005, 0x00000024,
    0x00000140, (u_int)__cplus_type_matcher, 0x0000006c, 0x00000404,
    0x04200e00, 0x00000004, 0x04040490, 0x05000000,
    0x00000240, 0x00000038, 0x00000168, (u_int)__cp_push_exception,
    0x00000090, 0x00000404, 0x04500e00, 0x00000004,
    0x08040493, 0x92000000, 0x00040406, 0x08910000,
    0x00000c04, 0x040a9000, 0x00000004, 0x00024005,
    0x00000024, 0x000001a4, (u_int)__cp_pop_exception, 0x000000c0,
    0x00000404, 0x04200e00, 0x00000004, 0x04040490,
    0x05000000, 0x00000240, 0x0000001c, 0x000001cc,
    (u_int)__uncatch_exception, 0x00000030, 0x00000404, 0x04100e00,
    0x00000004, 0x00024005, 0x0000005c, 0x000001ec,
    (u_int)__check_eh_spec, 0x000001c0, 0x00000404, 0x01b00e00,
    0x00000404, 0x040c9400, 0x00000004, 0x08040e93,
    0x9e000000, 0x00080404, 0x06970000, 0x00000804,
    0x04089600, 0x00000008, 0x08041092, 0x05000000,
    0x04040240, 0x95000000, 0x0004040a, 0x12910000,
    0x00000804, 0x00149000, 0x0000002c, 0x0000024c,
    (u_int)__throw_bad_cast, 0x00000080, 0x00000404, 0x04400e00,
    0x00000008, 0x0c040491, 0x05000000, 0x04040240,
    0x90000000, 0x00000006, 0x0000002c, 0x0000027c,
    (u_int)__throw_bad_typeid, 0x00000080, 0x00000404, 0x04400e00,
    0x00000008, 0x0c040491, 0x05000000, 0x04040240,
    0x90000000, 0x00000006, 0x0000001c, 0x000002ac,
    (u_int)uncaught_exception__Fv, 0x00000034, 0x00000404, 0x04100e00,
    0x00000004, 0x00024005, 0x0000001c, 0x000002cc,
    (u_int)what__C9exception, 0x00000040, 0x00000404, 0x04100e00,
    0x00000008, 0x00024005, 0x0000001c, 0x000002ec,
    (u_int)sym____13bad_exception, 0x00000030, 0x00000804, 0x04100e00,
    0x00000008, 0x00024005, 0x0000000c, 0x0000030c,
    (u_int)__13bad_exception, 0x00000014, 0x00000024, 0x0000031c,
    (u_int)__tf13bad_exception, 0x00000050, 0x00000404, 0x04200e00,
    0x00000008, 0x10040490, 0x05000000, 0x00000240,
    0x0000001c, 0x00000344, (u_int)sym____9exception, 0x00000030,
    0x00000804, 0x04100e00, 0x00000008, 0x00024005,
    0x0000000c, 0x00000364, (u_int)__9exception, 0x00000014,
    0x00000024, 0x00000374, (u_int)__tf9exception, 0x00000040,
    0x00000404, 0x04200e00, 0x00000008, 0x10040490,
    0x05000000, 0x00000240
};
/* __FRAME_BEGIN__ (.data, 924 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* .rodata 24 B */
const u_int sym__vt_13bad_exception[6] __asm__("_vt$13bad_exception") = {
    0x00000000, (u_int)__tf13bad_exception, 0x00000000, (u_int)sym____13bad_exception,
    0x00000000, (u_int)what__C9exception
};
/* .rodata 24 B */
const u_int sym__vt_9exception[6] __asm__("_vt$9exception") = {
    0x00000000, (u_int)__tf9exception, 0x00000000, (u_int)sym____9exception,
    0x00000000, (u_int)what__C9exception
};
/* __ti9exception (.sbss, 8 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* __ti13bad_exception (.bss, 12 B): emitted by the compiler (C++ type_info node or exception frame table) */
