/* Data of 298_libgcc2.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char __default_terminate[];
extern u_char __eh_rtime_match[];
extern u_char __empty[];
extern u_char __get_dynamic_handler_chain[];
extern u_char __get_eh_context[];
extern u_char __get_eh_info[];
extern u_char __get_eh_table_language[];
extern u_char __get_eh_table_version[];
extern u_char __rethrow[];
extern u_char __sjpopnthrow[];
extern u_char __sjthrow[];
extern u_char __terminate[];
extern u_char __throw[];
extern u_char __throw_type_match[];
extern u_char __unwinding_cleanup[];
extern u_char copy_reg[];
extern u_char eh_context_initialize[];
extern u_char eh_context_static[];
extern u_char find_exception_handler[];
extern u_char get_reg_addr[];
extern u_char new_eh_context[];
extern u_char next_stack_level[];
extern u_char old_find_exception_handler[];
extern u_char throw_helper[];

extern u_int __terminate_func[];
static u_int get_eh_context[];
extern u_int sym__GLOBAL__F___default_terminate[380] __asm__("_GLOBAL_$F$__default_terminate");

/* .data 4 B */
u_int __terminate_func[] = {
    (u_int)__default_terminate
};
/* .data 4 B */
static u_int get_eh_context[] = {
    (u_int)eh_context_initialize
};
/* .data 1520 B, size from next symbol */
u_int sym__GLOBAL__F___default_terminate[380] __asm__("_GLOBAL_$F$__default_terminate") = {
    0x00000010, 0x00000000, 0x78010001, 0x001d0c40,
    0x001f4009, 0x0000001c, 0x00000018, (u_int)__default_terminate,
    0x00000010, 0x00000404, 0x04100e00, 0x00000004,
    0x00024005, 0x0000001c, 0x00000038, (u_int)__terminate,
    0x00000024, 0x00000804, 0x04100e00, 0x00000008,
    0x00024005, 0x00000024, 0x00000058, (u_int)__throw_type_match,
    0x0000002c, 0x00000404, 0x04200e00, 0x00000004,
    0x04040490, 0x05000000, 0x00000240, 0x0000000c,
    0x00000080, (u_int)__empty, 0x00000008, 0x00000024,
    0x00000090, (u_int)new_eh_context, 0x00000050, 0x00000404,
    0x04200e00, 0x00000004, 0x04040490, 0x05000000,
    0x00000240, 0x0000001c, 0x000000b8, (u_int)__get_eh_context,
    0x00000024, 0x00000804, 0x04100e00, 0x00000008,
    0x00024005, 0x0000001c, 0x000000d8, (u_int)__get_eh_info,
    0x00000028, 0x00000804, 0x04100e00, 0x00000008,
    0x00024005, 0x0000001c, 0x000000f8, (u_int)eh_context_initialize,
    0x00000028, 0x00000804, 0x04100e00, 0x0000000c,
    0x00024005, 0x0000002c, 0x00000118, (u_int)eh_context_static,
    0x00000060, 0x00000404, 0x04300e00, 0x00000008,
    0x0c040491, 0x05000000, 0x08040240, 0x90000000,
    0x00000006, 0x0000001c, 0x00000148, (u_int)__get_dynamic_handler_chain,
    0x00000028, 0x00000804, 0x04100e00, 0x00000008,
    0x00024005, 0x000000b8, 0x00000168, (u_int)__sjthrow,
    0x00000178, 0x00000404, 0x0ed00e00, 0x00000804,
    0x04109e00, 0x00000004, 0x040e4005, 0x00000004,
    0x04041297, 0x96000000, 0x00040414, 0x16950000,
    0x00000404, 0x04189400, 0x00000004, 0x04041a93,
    0x92000000, 0x0004041c, 0x1e910000, 0x00000404,
    0x04209000, 0x00000004, 0x040401bf, 0xbe000000,
    0x00040402, 0x03bd0000, 0x00000404, 0x0404bc00,
    0x00000004, 0x040405bb, 0xba000000, 0x00040406,
    0x07b90000, 0x00000404, 0x0408b800, 0x00000004,
    0x040409b7, 0xb6000000, 0x0004040a, 0x0bb50000,
    0x00000404, 0x040cb400, 0x0000000c, 0x0ed01e0c,
    0x000000b0, 0x00000224, (u_int)__sjpopnthrow, 0x00000108,
    0x00000804, 0x0ed00e00, 0x00000804, 0x0e400500,
    0x00000404, 0x04109e00, 0x00000004, 0x04041297,
    0x96000000, 0x00040414, 0x16950000, 0x00000404,
    0x04189400, 0x00000004, 0x04041a93, 0x92000000,
    0x0004041c, 0x1e910000, 0x00000404, 0x04209000,
    0x00000004, 0x040401bf, 0xbe000000, 0x00040402,
    0x03bd0000, 0x00000404, 0x0404bc00, 0x00000004,
    0x040405bb, 0xba000000, 0x00040406, 0x07b90000,
    0x00000404, 0x0408b800, 0x00000004, 0x040409b7,
    0xb6000000, 0x0004040a, 0x0bb50000, 0x00000804,
    0x000cb400, 0x00000024, 0x000002d8, (u_int)__eh_rtime_match,
    0x00000048, 0x00000404, 0x04200e00, 0x00000004,
    0x04040490, 0x05000000, 0x00000240, 0x0000000c,
    0x00000300, (u_int)__get_eh_table_version, 0x00000008, 0x0000000c,
    0x00000310, (u_int)__get_eh_table_language, 0x00000008, 0x0000000c,
    0x00000320, (u_int)old_find_exception_handler, 0x000000d8, 0x00000050,
    0x00000330, (u_int)find_exception_handler, 0x00000144, 0x00000404,
    0x01800e00, 0x00000804, 0x04049600, 0x00000004,
    0x08040695, 0x94000000, 0x00080408, 0x0a930000,
    0x00000804, 0x040e9100, 0x00000008, 0x04024005,
    0x00000008, 0x04040c92, 0x90000000, 0x00000010,
    0x0000001c, 0x00000384, (u_int)get_reg_addr, 0x0000008c,
    0x00000404, 0x04100e00, 0x00000008, 0x00024005,
    0x00000030, 0x000003a4, (u_int)copy_reg, 0x0000007c,
    0x00000404, 0x04400e00, 0x00000004, 0x04040691,
    0x90000000, 0x000c0408, 0x04920000, 0x00000404,
    0x02400500, 0x0000002c, 0x000003d8, (u_int)next_stack_level,
    0x0000008c, 0x00000404, 0x04300e00, 0x00000004,
    0x08040491, 0x90000000, 0x00040406, 0x40050000,
    0x00000002, 0x0000000c, 0x00000408, (u_int)__unwinding_cleanup,
    0x00000008, 0x0000005c, 0x00000418, (u_int)throw_helper,
    0x0000031c, 0x00000404, 0x0da00e00, 0x00000404,
    0x04049e00, 0x00000004, 0x08040896, 0x95000000,
    0x0004040a, 0x0c940000, 0x00000804, 0x040e9300,
    0x00000008, 0x08041092, 0x05000000, 0x08040240,
    0x97000000, 0x00040406, 0x12910000, 0x00000404,
    0x00149000, 0x000000b8, 0x00000478, (u_int)__throw,
    0x000001c4, 0x00000404, 0x0df00e00, 0x00000804,
    0x04109e00, 0x00000004, 0x040e4005, 0x00000004,
    0x04041297, 0x96000000, 0x00040414, 0x16950000,
    0x00000404, 0x04189400, 0x00000004, 0x04041a93,
    0x92000000, 0x0004041c, 0x1e910000, 0x00000404,
    0x04209000, 0x00000004, 0x040401bf, 0xbe000000,
    0x00040402, 0x03bd0000, 0x00000404, 0x0404bc00,
    0x00000004, 0x040405bb, 0xba000000, 0x00040406,
    0x07b90000, 0x00000404, 0x0408b800, 0x00000004,
    0x040409b7, 0xb6000000, 0x0004040a, 0x0bb50000,
    0x00000404, 0x040cb400, 0x0000000c, 0x0df01e0c,
    0x000000b8, 0x00000534, (u_int)__rethrow, 0x000001d8,
    0x00000404, 0x0e800e00, 0x00000804, 0x04109e00,
    0x00000004, 0x0e801e0c, 0x00000404, 0x0e400500,
    0x00000404, 0x04129700, 0x00000004, 0x04041496,
    0x95000000, 0x00040416, 0x18940000, 0x00000404,
    0x041a9300, 0x00000004, 0x04041c92, 0x91000000,
    0x0004041e, 0x20900000, 0x00000404, 0x0401bf00,
    0x00000004, 0x040402be, 0xbd000000, 0x00040403,
    0x04bc0000, 0x00000404, 0x0405bb00, 0x00000004,
    0x040406ba, 0xb9000000, 0x00040407, 0x08b80000,
    0x00000404, 0x0409b700, 0x00000004, 0x04040ab6,
    0xb5000000, 0x0004040b, 0x0cb40000
};
/* __FRAME_BEGIN__ (.data, 1520 B): emitted by the compiler (C++ type_info node or exception frame table) */
/* eh.39 (.bss, 16 B): function-local static, defined by its function source */
/* initialized.40 (.bss, 8 B): function-local static, defined by its function source */
/* top_elt.41 (.bss, 8 B): function-local static, defined by its function source */
