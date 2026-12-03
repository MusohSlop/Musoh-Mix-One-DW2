/* Data of 047_option.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


#if DW2_REGION >= DW2_REGION_EU
static u_int sym_data_432[8] __asm__("data.432");
static u_int sym_data2_433[12] __asm__("data2.433");
#elif DW2_REGION >= DW2_REGION_US
static u_int sym_data_429[8] __asm__("data.429");
static u_int sym_data2_430[12] __asm__("data2.430");
#else
static u_int sym_data_429[6] __asm__("data.429");
#endif
static u_int od_man[168];
static u_int chrsel_udlr[112];
static const u_int MODEL2FTX_TABLE[87];
static const u_int OP_LEADER_WEAPON_TABLE[11];
static u_int OP_MODEL_MAX_LEADER_NUM[1];
static u_int OP_MODEL_MAX_SOLDIER_NUM[1];
static u_int OP_MODEL_MAX_WEAPON_NUM[1];
static u_int OP_MODEL_MAX_HORSE_NUM[1];
static u_int OP_MODEL_MAX_STAGE_NUM[1];
static u_int OP_MODEL_MAX_ETC_NUM[1];
#if DW2_REGION >= DW2_REGION_US
#else
static u_char sym_name_437[8] __asm__("name.437");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int ocp[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char ocp[4];
#endif
#if DW2_REGION == DW2_REGION_DE
static u_char sym_msg_440[256] __asm__("msg.440");
#elif DW2_REGION >= DW2_REGION_EU
static u_char sym_msg_440[264] __asm__("msg.440");
#elif DW2_REGION >= DW2_REGION_US
static u_char sym_msg_437[264] __asm__("msg.437");
#else
static u_char sym_msg_436[256] __asm__("msg.436");
#endif

#if DW2_REGION >= DW2_REGION_EU
/* .data 32 B */
static u_int sym_data_432[8] __asm__("data.432") = {
    0x0000016c, 0x0000000c, 0x0000000e, 0x00000018,
    0x00000020, 0x00000064, 0x00000010, 0x00000018
#elif DW2_REGION >= DW2_REGION_US
/* .data 32 B */
static u_int sym_data_429[8] __asm__("data.429") = {
    0x0000016c, 0x0000000c, 0x0000000e, 0x00000018,
    0x00000020, 0x00000058, 0x00000010, 0x00000018
#else
/* .data 24 B */
static u_int sym_data_429[6] __asm__("data.429") = {
    0x000001c0, 0x00000018, 0x00000018, 0x00000040,
    0x00000058, 0x00000018
#endif
};
#if DW2_REGION >= DW2_REGION_EU
/* .data 48 B */
static u_int sym_data2_433[12] __asm__("data2.433") = {
    0x00000000, 0x00000050, 0x0000010c, 0x000001bc,
    0x00000000, 0x00000050, 0x0000012c, 0x000001bc,
    0x00000000, 0x00000050, 0x00000144, 0x000001b0
};
/* fmt.441 (.data, 96 B): function-local static, defined by its function source */
/* zahyou.457 (.data, 144 B): function-local static, defined by its function source */
#elif DW2_REGION >= DW2_REGION_US
/* .data 48 B */
static u_int sym_data2_430[12] __asm__("data2.430") = {
    0x00000000, 0x00000050, 0x0000010c, 0x000001bc,
    0x00000000, 0x00000050, 0x0000012c, 0x000001bc,
    0x00000000, 0x00000050, 0x00000144, 0x000001b0
};
/* fmt.438 (.data, 96 B): function-local static, defined by its function source */
/* zahyou.454 (.data, 144 B): function-local static, defined by its function source */
#else
/* fmt.438 (.data, 24 B): function-local static, defined by its function source */
/* zahyou.454 (.data, 144 B): function-local static, defined by its function source */
#endif
/* .data 672 B */
static u_int od_man[168] = {
    0x00000005, 0x00000015, 0x0000000a, 0x0000000b,
    0x00000018, 0x0000000d, 0x00000014, 0x00000015,
    0x00000005, 0x00000001, 0x0000000a, 0x00000012,
    0x00000018, 0x0000001a, 0x00000008, 0x00000010,
    0x00000008, 0x0000000f, 0x00000018, 0x0000001a,
    0x0000000d, 0x00000001, 0x0000000a, 0x00000005,
    0x00000008, 0x00000005, 0x0000001a, 0x00000003,
    0x00000017, 0x00000019, 0x0000000e, 0x0000000c,
    0x00000008, 0x0000000d, 0x0000001a, 0x00000018,
    0x00000017, 0x00000014, 0x00000011, 0x00000000,
    0x00000007, 0x00000009, 0x00000017, 0x00000019,
    0x00000015, 0x0000000d, 0x0000001a, 0x00000008,
    0x00000015, 0x00000008, 0x00000014, 0x00000011,
    0x00000012, 0x00000000, 0x0000000d, 0x00000013,
    0x00000015, 0x00000019, 0x0000000f, 0x00000017,
    0x00000012, 0x00000001, 0x0000000a, 0x00000005,
    0x00000009, 0x0000000b, 0x00000012, 0x0000000a,
    0x00000001, 0x0000000f, 0x00000019, 0x00000017,
    0x0000000e, 0x00000004, 0x00000014, 0x00000006,
    0x0000001b, 0x00000010, 0x00000004, 0x00000002,
    0x00000010, 0x00000003, 0x00000004, 0x0000001b,
    0x00000006, 0x00000016, 0x00000018, 0x00000001,
    0x00000007, 0x0000000f, 0x0000001b, 0x00000004,
    0x00000010, 0x00000013, 0x00000002, 0x0000000c,
    0x00000005, 0x00000015, 0x0000000a, 0x0000000b,
    0x00000018, 0x0000000d, 0x00000014, 0x00000015,
    0x00000005, 0x00000001, 0x0000000a, 0x00000018,
    0x0000001a, 0x00000008, 0x00000012, 0x00000010,
    0x00000008, 0x0000000f, 0x00000018, 0x0000000d,
    0x0000001a, 0x00000001, 0x0000000a, 0x00000005,
    0x00000004, 0x00000014, 0x00000004, 0x00000004,
    0x00000004, 0x00000014, 0x00000004, 0x00000014,
    0x00000004, 0x0000001a, 0x0000000d, 0x00000014,
    0x00000015, 0x00000019, 0x00000018, 0x00000004,
    0x00000019, 0x00000014, 0x00000006, 0x00000004,
    0x00000014, 0x0000000f, 0x00000014, 0x00000004,
    0x00000004, 0x00000014, 0x00000004, 0x00000004,
    0x00000004, 0x00000014, 0x00000004, 0x00000014,
    0x00000004, 0x0000001a, 0x0000000d, 0x00000014,
    0x00000015, 0x00000019, 0x00000018, 0x00000004,
    0x00000019, 0x00000014, 0x00000006, 0x00000004,
    0x00000014, 0x0000000f, 0x00000014, 0x00000004
};
/* .data 448 B */
static u_int chrsel_udlr[112] = {
    0x00000017, 0x00000008, 0x00000007, 0x00000001,
    0x00000018, 0x00000009, 0x00000000, 0x00000002,
    0x00000019, 0x0000000a, 0x00000001, 0x00000003,
    0x0000001a, 0x0000000b, 0x00000002, 0x00000004,
    0x0000001b, 0x0000000c, 0x00000003, 0x00000005,
    0x00000014, 0x0000000d, 0x00000004, 0x00000006,
    0x00000015, 0x0000000e, 0x00000005, 0x00000007,
    0x00000016, 0x00000016, 0x00000006, 0x00000000,
    0x00000000, 0x0000000f, 0x0000000e, 0x00000009,
    0x00000001, 0x00000010, 0x00000008, 0x0000000a,
    0x00000002, 0x00000011, 0x00000009, 0x0000000b,
    0x00000003, 0x00000012, 0x0000000a, 0x0000000c,
    0x00000004, 0x00000013, 0x0000000b, 0x0000000d,
    0x00000005, 0x00000014, 0x0000000c, 0x0000000e,
    0x00000006, 0x00000015, 0x0000000d, 0x00000008,
    0x00000008, 0x00000017, 0x00000016, 0x00000010,
    0x00000009, 0x00000018, 0x0000000f, 0x00000011,
    0x0000000a, 0x00000019, 0x00000010, 0x00000012,
    0x0000000b, 0x0000001a, 0x00000011, 0x00000013,
    0x0000000c, 0x0000001b, 0x00000012, 0x00000014,
    0x0000000d, 0x00000005, 0x00000013, 0x00000015,
    0x0000000e, 0x00000006, 0x00000014, 0x00000016,
    0x00000007, 0x00000007, 0x00000015, 0x0000000f,
    0x0000000f, 0x00000000, 0x0000001b, 0x00000018,
    0x00000010, 0x00000001, 0x00000017, 0x00000019,
    0x00000011, 0x00000002, 0x00000018, 0x0000001a,
    0x00000012, 0x00000003, 0x00000019, 0x0000001b,
    0x00000013, 0x00000004, 0x0000001a, 0x00000017
};
/* .rodata 348 B */
static const u_int MODEL2FTX_TABLE[87] = {
    0x00000005, 0x00000006, 0x00000007, 0x00000008,
    0x00000009, 0x0000000a, 0x0000000b, 0x0000000c,
    0x0000000d, 0x0000000e, 0x0000000f, 0x00000010,
    0x00000011, 0x00000012, 0x00000013, 0x00000014,
    0x00000015, 0x00000016, 0x00000017, 0x00000018,
    0x00000019, 0x0000001a, 0x0000001b, 0x0000001c,
    0x0000001d, 0x0000001e, 0x0000001f, 0x00000020,
    0x00000021, 0x00000022, 0x00000023, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000003, 0x00000003, 0x00000003,
    0x00000003, 0x00000004, 0x00000024, 0x00000025,
    0x00000026, 0x00000027, 0x00000028, 0x00000029,
    0x0000002a, 0x0000002b, 0x00000001, 0x0000002c,
    0x0000002d, 0x00000025, 0x0000002e, 0x00000026,
    0x00000027, 0x0000002f, 0x00000030, 0x00000028,
    0x00000031, 0x00000032, 0x00000029, 0x00000033,
    0x00000034, 0x0000002a, 0x00000035, 0x0000002b,
    0x00000002, 0x00000036, 0x0000002a, 0x00000037,
    0x00000038, 0x00000000, 0x00000003
};
/* .rodata 44 B */
static const u_int OP_LEADER_WEAPON_TABLE[11] = {
    0x0000001f, 0x00000028, 0x00000029, 0x00000022,
    0x0000002a, 0x00000020, 0x00000022, 0x00000022,
    0x00000025, 0x00000022, 0x00000022
};
/* .sdata 4 B */
static u_int OP_MODEL_MAX_LEADER_NUM[1] = {
    0x0000001c
};
/* .sdata 4 B */
static u_int OP_MODEL_MAX_SOLDIER_NUM[1] = {
    0x00000003
};
/* .sdata 4 B */
static u_int OP_MODEL_MAX_WEAPON_NUM[1] = {
    0x00000016
};
/* .sdata 4 B */
static u_int OP_MODEL_MAX_HORSE_NUM[1] = {
    0x00000002
};
/* .sdata 4 B */
static u_int OP_MODEL_MAX_STAGE_NUM[1] = {
    0x0000001e
};
/* .sdata 4 B */
static u_int OP_MODEL_MAX_ETC_NUM[1] = {
    0x00000002
};
#if DW2_REGION >= DW2_REGION_US
#else
/* .sbss 8 B, size from next symbol */
static u_char sym_name_437[8] __asm__("name.437");
#endif
/* .sbss 4 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int ocp[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char ocp[4];
#endif
#if DW2_REGION == DW2_REGION_DE
/* .bss 256 B, size from next symbol */
static u_char sym_msg_440[256] __asm__("msg.440");
#elif DW2_REGION >= DW2_REGION_EU
/* .bss 264 B, size from next symbol */
static u_char sym_msg_440[264] __asm__("msg.440");
#elif DW2_REGION >= DW2_REGION_US
/* .bss 264 B, size from next symbol */
static u_char sym_msg_437[264] __asm__("msg.437");
#else
/* .bss 256 B, size from next symbol */
static u_char sym_msg_436[256] __asm__("msg.436");
#endif
