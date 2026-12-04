/* Data of 068_stgclear.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif

#if DW2_REGION >= DW2_REGION_EU
extern u_char KPutsSeatCaution[];
#elif DW2_REGION >= DW2_REGION_US
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   cl0_mj_xy+0x0: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x92ea)
 *   cl1_mj_xy+0x0: pointer to static group_buff of 017_minimap.c (+0x7d80)
 *   cl2_mj_xy+0x0: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x92dc)
 *   cl2_mj_xy+0x70: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x932c)
 *   cl2_mj_xy+0x90: pointer to static kc of 044_kanji.c (+0x13128)
 *   cl3_mj_xy+0x0: pointer 0x3e0018 into anonymous .gcc_except_table
 */
#else
/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   cl1_mj_xy+0x0: pointer to static unit_buff of 017_minimap.c (+0x10168)
 *   cl2_mj_xy+0x6c: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x8cc8)
 *   cl3_mj_xy+0x0: pointer to static group_buff of 017_minimap.c (+0xdcd8)
 */
#endif

#if DW2_REGION >= DW2_REGION_EU
static u_char cl0_mj_xy[126];
#elif DW2_REGION >= DW2_REGION_US
extern u_char KPutsSeatNoClear[];

static u_int cl0_mj_xy[28];
#else
extern u_char KPutsTbfSpace[];
extern u_char _start[];

static u_int cl0_mj_xy[21];
#endif
static u_int cl0_g_xy[8];
static u_int cl0_star_xy[9];
#if DW2_REGION >= DW2_REGION_US
static u_int cl1_mj_xy[56];
#else
static u_int cl1_mj_xy[42];
#endif
static u_int cl1_data_max[7];
static u_int cl1_xy[];
#if DW2_REGION >= DW2_REGION_US
static u_int cl2_mj_xy[52];
#else
static u_int cl2_mj_xy[39];
#endif
static u_int cl2_g_xy[];
#if DW2_REGION >= DW2_REGION_US
static u_int cl3_mj_xy[32];
#else
static u_int cl3_mj_xy[24];
#endif
static u_int cl3_data_max[3];
static u_int WinPoseRotY[28];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const stgclear_explain[8];
#else
static const u_int stgclear_explain[8];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const cl0_moji[5];
#else
static const u_int cl0_moji[5];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const cl1_moji[14];
#else
static const u_int cl1_moji[14];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const cl2_moji[9];
#else
static const u_int cl2_moji[9];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const cl3_moji[4];
#else
static const u_int cl3_moji[4];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *const cl3_data[3];
#else
static const u_int cl3_data[3];
#endif
static u_int cl0_leader_xy[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int cl0buf[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_int cl0buf[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int cl1buf[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_int cl1buf[1];
#endif
static u_int cl2_data_max[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int cl2buf[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_int cl2buf[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int cl3buf[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_int cl3buf[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int stgclear_unit[2] __attribute__((aligned(16)));
#else
extern u_int stgclear_unit[1];
#endif

#if DW2_REGION == DW2_REGION_FR
/* .data 126 B */
static u_char cl0_mj_xy[126] = {
    0xd8, 0x00, 0x52, 0x00, 0xd0, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00,
    0x10, 0x00, 0x14, 0x00, 0x01, 0x00, 0x10, 0x00, 0x80, 0x00, 0x9c, 0x00,
    0x14, 0x00, 0x0f, 0x00, 0x01, 0x00, 0x0b, 0x00, 0x14, 0x00, 0x01, 0x00,
    0xa4, 0x00, 0x80, 0x00, 0x50, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00,
    0x10, 0x00, 0x14, 0x00, 0x00, 0x00, 0x8c, 0x01, 0x80, 0x00, 0x50, 0x00,
    0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00, 0x10, 0x00, 0x14, 0x00, 0x00, 0x00,
    0xd4, 0x01, 0x80, 0x00, 0x9c, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x01, 0x00,
    0x0b, 0x00, 0x14, 0x00, 0x01, 0x00, 0x18, 0x00, 0x5c, 0x00, 0xd8, 0x00,
    0x16, 0x00, 0x0f, 0x00, 0x05, 0x00, 0x0c, 0x00, 0x16, 0x00, 0x00, 0x00,
    0xa5, 0x01, 0x5c, 0x00, 0xd8, 0x00, 0x16, 0x00, 0x0f, 0x00, 0x04, 0x00,
    0x0c, 0x00, 0x16, 0x00, 0x00, 0x00
#elif DW2_REGION == DW2_REGION_DE
/* .data 126 B */
static u_char cl0_mj_xy[126] = {
    0xda, 0x00, 0x52, 0x00, 0xcc, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00,
    0x0c, 0x00, 0x14, 0x00, 0x01, 0x00, 0x10, 0x00, 0x80, 0x00, 0x9c, 0x00,
    0x14, 0x00, 0x0f, 0x00, 0x01, 0x00, 0x0b, 0x00, 0x14, 0x00, 0x01, 0x00,
    0xb4, 0x00, 0x80, 0x00, 0x64, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00,
    0x0c, 0x00, 0x14, 0x00, 0x00, 0x00, 0x68, 0x01, 0x80, 0x00, 0x64, 0x00,
    0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00, 0x0c, 0x00, 0x14, 0x00, 0x00, 0x00,
    0xd4, 0x01, 0x80, 0x00, 0x9c, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x01, 0x00,
    0x0b, 0x00, 0x14, 0x00, 0x01, 0x00, 0x18, 0x00, 0x5c, 0x00, 0xd8, 0x00,
    0x16, 0x00, 0x0f, 0x00, 0x05, 0x00, 0x0c, 0x00, 0x16, 0x00, 0x00, 0x00,
    0xa5, 0x01, 0x5c, 0x00, 0xd8, 0x00, 0x16, 0x00, 0x0f, 0x00, 0x04, 0x00,
    0x0c, 0x00, 0x16, 0x00, 0x00, 0x00
#elif DW2_REGION >= DW2_REGION_EU
/* .data 126 B */
static u_char cl0_mj_xy[126] = {
    0xde, 0x00, 0x54, 0x00, 0xc4, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00,
    0x0e, 0x00, 0x14, 0x00, 0x01, 0x00, 0x10, 0x00, 0x80, 0x00, 0x9c, 0x00,
    0x14, 0x00, 0x0f, 0x00, 0x01, 0x00, 0x0e, 0x00, 0x14, 0x00, 0x01, 0x00,
    0xac, 0x00, 0x80, 0x00, 0x54, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00,
    0x0e, 0x00, 0x14, 0x00, 0x00, 0x00, 0x80, 0x01, 0x80, 0x00, 0x54, 0x00,
    0x14, 0x00, 0x0f, 0x00, 0x0b, 0x00, 0x0e, 0x00, 0x14, 0x00, 0x00, 0x00,
    0xd4, 0x01, 0x80, 0x00, 0x9c, 0x00, 0x14, 0x00, 0x0f, 0x00, 0x01, 0x00,
    0x0e, 0x00, 0x14, 0x00, 0x01, 0x00, 0x18, 0x00, 0x5c, 0x00, 0xd8, 0x00,
    0x16, 0x00, 0x0f, 0x00, 0x05, 0x00, 0x0c, 0x00, 0x16, 0x00, 0x00, 0x00,
    0xa5, 0x01, 0x5c, 0x00, 0xd8, 0x00, 0x16, 0x00, 0x0f, 0x00, 0x04, 0x00,
    0x0c, 0x00, 0x16, 0x00, 0x00, 0x00
#elif DW2_REGION >= DW2_REGION_US
/* .data 112 B */
static u_int cl0_mj_xy[28] = {
    0x004800fa, 0x001400c4, 0x000b000f, 0x0014000e,
    0x00800024, 0x001400a8, 0x0001000f, 0x0014000e,
    0x008000bc, 0x00140054, 0x000b000f, 0x0014000e,
    0x00800194, 0x00140054, 0x000b000f, 0x0014000e,
    0x008001f2, 0x001400a8, 0x0001000f, 0x0014000e,
    0x00500018, 0x001600d8, 0x0005000f, 0x0016000c,
    0x005001a5, 0x001600d8, 0x0004000f, 0x0016000c
#else
/* .data 84 B */
static u_int cl0_mj_xy[21] = {
    0x00480120, 0x00100040, 0x000b000f, 0x00800021,
    0x00100030, 0x0001000f, 0x00800068, 0x00100020,
    0x000b000f, 0x008001f8, 0x00100020, 0x000b000f,
    0x0080022e, 0x00100030, 0x0001000f, 0x00500018,
    0x00200060, 0x0005000f, 0x00500208, 0x00200060,
    0x0004000f
#endif
};
/* .data 32 B */
static u_int cl0_g_xy[8] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00780010, 0x007a00e8, 0x00780270, 0x007a0198,
    0x00680140, 0x007000e8, 0x00680140, 0x00700198
#elif DW2_REGION >= DW2_REGION_US
    0x00780010, 0x007a00e8, 0x00780270, 0x007a0198,
    0x005c0140, 0x006400e8, 0x005c0140, 0x00640198
#else
    0x00780010, 0x007a00a0, 0x00780270, 0x007a01e0,
    0x005c0140, 0x006400e8, 0x005c0140, 0x00640198
#endif
};
/* .data 36 B */
static u_int cl0_star_xy[9] = {
#if DW2_REGION >= DW2_REGION_EU
    0x009800bc, 0x00a000c4, 0x00c002f0, 0x00d00300,
    0x01bc0026, 0x01c40098, 0x02f000a0, 0x030000c0,
#elif DW2_REGION >= DW2_REGION_US
    0x009800bc, 0x00a000c4, 0x00c002f0, 0x00d00300,
    0x01c80026, 0x01d00098, 0x02f000a0, 0x030000c0,
#else
    0x0098005c, 0x00a00064, 0x00c002f0, 0x00d00300,
    0x021c0026, 0x02240098, 0x02f000a0, 0x030000c0,
#endif
    0x002600d0
};
#if DW2_REGION >= DW2_REGION_EU
/* .data 224 B */
static u_int cl1_mj_xy[56] = {
    0x00580140, 0x00140042, 0x000a000f, 0x0014000b,
    0x006c0018, 0x0014006e, 0x000e000f, 0x0014000b,
    0x00840018, 0x001400b0, 0x0002000f, 0x0014000b,
    0x01400018, 0x0014009a, 0x000a000f, 0x0014000b,
    0x01580018, 0x0014004d, 0x000b000f, 0x0014000b,
    0x01880018, 0x00140042, 0x0001000f, 0x0014000b,
    0x006c0110, 0x0014000b, 0x000e000f, 0x0014000b,
    0x006c00cc, 0x00140034, 0x000f000f, 0x0014000b,
    0x006c0140, 0x00140034, 0x000f000f, 0x0014000b,
    0x00840140, 0x00140034, 0x000f000f, 0x0014000b,
    0x014000bc, 0x0014004e, 0x000f000f, 0x0014000b,
    0x01400140, 0x00140034, 0x000f000f, 0x0014000b,
    0x01580140, 0x00140034, 0x000f000f, 0x0014000b,
    0x01880135, 0x00140041, 0x000f000f, 0x0014000b
#elif DW2_REGION >= DW2_REGION_US
/* .data 224 B */
static u_int cl1_mj_xy[56] = {
    0x00400140, 0x00140042, 0x000a000f, 0x0014000b,
    0x00540018, 0x0014006e, 0x000e000f, 0x0014000b,
    0x006c0018, 0x001400b0, 0x0002000f, 0x0014000b,
    0x01280018, 0x0014006e, 0x000a000f, 0x0014000b,
    0x01400018, 0x0014004d, 0x000b000f, 0x0014000b,
    0x01700018, 0x00140042, 0x0001000f, 0x0014000b,
    0x00540110, 0x0014000b, 0x000e000f, 0x0014000b,
    0x005400cc, 0x00140034, 0x000f000f, 0x0014000b,
    0x00540140, 0x00140034, 0x000f000f, 0x0014000b,
    0x006c0140, 0x00140034, 0x000f000f, 0x0014000b,
    0x012800bc, 0x0014004e, 0x000f000f, 0x0014000b,
    0x01280140, 0x00140034, 0x000f000f, 0x0014000b,
    0x01400140, 0x00140034, 0x000f000f, 0x0014000b,
    0x01700135, 0x00140041, 0x000f000f, 0x0014000b
#else
/* .data 168 B */
static u_int cl1_mj_xy[42] = {
    0x00400128, 0x00100060, 0x000a000f, 0x00540018,
    0x00100090, 0x000e000f, 0x006c0018, 0x00100090,
    0x0002000f, 0x01080018, 0x001000a0, 0x000a000f,
    0x01200018, 0x00100070, 0x000b000f, 0x01500018,
    0x00100080, 0x0001000f, 0x00540110, 0x00100010,
    0x000e000f, 0x005400cc, 0x00100040, 0x000f000f,
    0x00540140, 0x00100040, 0x000f000f, 0x00880140,
    0x00100040, 0x000f000f, 0x010800bc, 0x00100050,
    0x000f000f, 0x01080140, 0x00100040, 0x000f000f,
    0x01200140, 0x00100040, 0x000f000f, 0x01500130,
    0x00100050, 0x000f000f
#endif
};
/* .data 28 B */
static u_int cl1_data_max[7] = {
    0x0000270f, 0x0000270f, 0x0000270f, 0x0000176f,
    0x000007d0, 0x0000270f, 0x0001869f
};
/* .data 8 B */
static u_int cl1_xy[] = {
#if DW2_REGION >= DW2_REGION_EU
    0x01780018, 0x017a0190
#elif DW2_REGION >= DW2_REGION_US
    0x01600018, 0x01620190
#else
    0x01400018, 0x01420190
#endif
};
#if DW2_REGION >= DW2_REGION_EU
/* .data 208 B */
static u_int cl2_mj_xy[52] = {
    0x006000ec, 0x00140042, 0x000a000f, 0x0014000b,
    0x007c0020, 0x00140037, 0x000b000f, 0x0014000b,
    0x00ec0018, 0x0018004e, 0x000f000f, 0x0018000d,
    0x010c0020, 0x00140042, 0x000e000f, 0x0014000b,
    0x01280020, 0x00140037, 0x000b000f, 0x0014000b,
    0x01440020, 0x00140037, 0x0002000f, 0x0014000b,
    0x010c0090, 0x0018000d, 0x000e000f, 0x0018000d,
    0x0060013c, 0x0014004e, 0x000f000f, 0x0014000b,
    0x010c0072, 0x0018000f, 0x000f000f, 0x0018000d,
    0x005c0018, 0x001800c3, 0x000f000f, 0x0018000d,
    0x007c0074, 0x0018012b, 0x000f000f, 0x0018000d,
    0x01280074, 0x001800a9, 0x000f000f, 0x0018000d,
    0x01440074, 0x0018008f, 0x000f000f, 0x0018000d
#elif DW2_REGION >= DW2_REGION_US
/* .data 208 B */
static u_int cl2_mj_xy[52] = {
    0x004800ec, 0x00140042, 0x000a000f, 0x0014000b,
    0x00640020, 0x00140037, 0x000b000f, 0x0014000b,
    0x00d40018, 0x0018004e, 0x000f000f, 0x0018000d,
    0x00f40020, 0x00140042, 0x000e000f, 0x0014000b,
    0x01100020, 0x00140037, 0x000b000f, 0x0014000b,
    0x012c0020, 0x00140037, 0x0002000f, 0x0014000b,
    0x00f40090, 0x0018000d, 0x000e000f, 0x0018000d,
    0x0048013c, 0x0014004e, 0x000f000f, 0x0014000b,
    0x00f40072, 0x0018000f, 0x000f000f, 0x0018000d,
    0x00440018, 0x001800c3, 0x000f000f, 0x0018000d,
    0x00640074, 0x001800dd, 0x000f000f, 0x0018000d,
    0x01100074, 0x001800a9, 0x000f000f, 0x0018000d,
    0x012c0074, 0x00180068, 0x000f000f, 0x0018000d
#else
/* .data 156 B */
static u_int cl2_mj_xy[39] = {
    0x00480090, 0x00140028, 0x000a000f, 0x00640020,
    0x00140028, 0x000b000f, 0x00d40018, 0x00180048,
    0x000f000f, 0x00f40020, 0x00140028, 0x000e000f,
    0x01100020, 0x00140028, 0x000b000f, 0x012c0020,
    0x00140028, 0x0002000f, 0x00f4008c, 0x00180018,
    0x000e000f, 0x004800d0, 0x00140078, 0x000f000f,
    0x00f40074, 0x00180018, 0x000f000f, 0x00440018,
    0x00180048, 0x000f000f, 0x00640074, 0x00180078,
    0x000f000f, 0x01100074, 0x00180078, 0x000f000f,
    0x012c0074, 0x00180030, 0x000f000f
#endif
};
/* .data 8 B */
static u_int cl2_g_xy[] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00dc0018, 0x00de0190
#else
    0x00c40018, 0x00c60190
#endif
};
#if DW2_REGION >= DW2_REGION_EU
/* .data 128 B */
static u_int cl3_mj_xy[32] = {
    0x00520018, 0x001c0060, 0x0002000f, 0x001c0010,
    0x00740036, 0x0014004d, 0x0001000f, 0x0014000b,
    0x007400ec, 0x00140042, 0x000a000f, 0x0014000b,
    0x00740136, 0x0014006e, 0x000e000f, 0x0014000b,
    0x008c000c, 0x00180036, 0x000b000f, 0x00180010,
    0x008c0036, 0x001800b4, 0x000f000f, 0x0018000c,
    0x008c00de, 0x00180054, 0x000f000f, 0x0018000c,
    0x008c0134, 0x00180046, 0x000f000f, 0x0018000c
#elif DW2_REGION >= DW2_REGION_US
/* .data 128 B */
static u_int cl3_mj_xy[32] = {
    0x003e0018, 0x001c0060, 0x0002000f, 0x001c0010,
    0x00580036, 0x0014004d, 0x0001000f, 0x0014000b,
    0x005800ec, 0x00140042, 0x000a000f, 0x0014000b,
    0x00580136, 0x0014006e, 0x000e000f, 0x0014000b,
    0x0074000c, 0x00180036, 0x000b000f, 0x00180010,
    0x00740036, 0x001800b4, 0x000f000f, 0x0018000c,
    0x007400de, 0x00180054, 0x000f000f, 0x0018000c,
    0x00740134, 0x00180046, 0x000f000f, 0x0018000c
#else
/* .data 96 B */
static u_int cl3_mj_xy[24] = {
    0x003e0018, 0x00180060, 0x0002000f, 0x005c0040,
    0x00120024, 0x0001000f, 0x005c00a4, 0x00120024,
    0x000a000f, 0x005c0114, 0x00120048, 0x000e000f,
    0x00740010, 0x00140028, 0x000b000f, 0x00700040,
    0x00180048, 0x000f000f, 0x007400a4, 0x00140064,
    0x000f000f, 0x00740114, 0x00140050, 0x000f000f
#endif
};
/* .data 12 B */
static u_int cl3_data_max[3] = {
    0x0000000a, 0x0001869f, 0x0000270f
};
/* .data 112 B */
static u_int WinPoseRotY[28] = {
    0x00000000, 0x3f137207, 0xbe44980a, 0x3f0a8264,
    0x3fac0508, 0x3e97e9d9, 0xbe32b8c3, 0x3f25514e,
    0x3f137207, 0x3e860a92, 0x3f88467b, 0x00000000,
    0xbf060a92, 0xbe0efa35, 0x3f1c61ab, 0x3f490fdb,
    0x3e20d97c, 0x00000000, 0xbf0192c0, 0xbe685697,
    0x00000000, 0x00000000, 0xbe20d97c, 0x3e44980a,
    0x3e44980a, 0x3e20d97c
};
/* snum.291 (.data, 12 B): function-local static, defined by its function source */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 32 B */
static char *const stgclear_explain[8] = {
#if DW2_REGION == DW2_REGION_FR
    "Appuyez sur le touche \277 pour abandonner la relecture.", "Appuyez sur le touche \277 pour afficher l'\262cran suivant. Appuyez sur le touche \301 pour relire.", "Appuyez sur le touche \277 pour arr\264ter le jeu.", "Appuyez sur le touche \277 pour afficher l'\262cran suivant.",
    "Appuyez sur le touche \277 pour afficher l'\262cran suivant.", "Appuyez sur le touche \277 pour afficher la bataille suivante.", "Appuyez sur le touche \277.", "Appuyez sur le touche \277 pour arr\264ter le jeu."
#elif DW2_REGION == DW2_REGION_DE
    "Wiederholung abbrechen: \277-Taste dr|cken.", "Weiter zum n{chsten Bildschirm: \277-Taste dr|cken. Informationen erneut abspielen: \301-Taste dr|cken.", "Spiel beenden: \277-Taste dr|cken.", "N{chster Bildschirm: \277-Taste dr|cken.",
    "N{chster Bildschirm: \277-Taste dr|cken.", "N{chste Schlacht: \277-Taste dr|cken.", "Bitte dr|cken Sie \277-Taste.", "Spiel beenden: \277-Taste dr|cken."
#elif DW2_REGION >= DW2_REGION_EU
    "Skip the replay by pressing the \277 button.", "Advance to the next screen by pressing the \277 button. Replay the review by pressing the \301 button.", "End the game by pressing the \277 button.", "Advance to the next screen by pressing the \277 button.",
    "Advance to the next screen by pressing the \277 button.", "Advance to the next Battle by pressing the \277 button.", "Please press the \277 button.", "End the game by pressing the \277 button."
#elif DW2_REGION >= DW2_REGION_US
    "Skip the replay by pressing the | button.", "Advance to the next screen by pressing the | button. Replay the review by pressing the ~ button.", "End the game by pressing the | button.", "Advance to the next screen by pressing the | button.",
    "Advance to the next screen by pressing the | button.", "Advance to the next Battle by pressing the | button.", "Please press the | button.", "End the game by pressing the | button."
#else
    "\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203\212\203v\203\214\203C\202\360\203X\203L\203b\203v\202\305\202\253\202\334\202\267\201B", "\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B\201\242\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203\212\203v\203\214\203C\202\360\214J\202\350\225\324\202\265\202\334\202\267\201B", "\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203Q\201[\203\200\202\360\217I\227\271\202\265\202\334\202\267\201B", "\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B",
    "\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B", "\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\220\355\217\352\202\311\220i\202\335\202\334\202\267\201B", "\201\233\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B", "\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203Q\201[\203\200\202\360\217I\227\271\202\265\202\334\202\267\201B"
#endif
};
#else
/* .rodata 32 B */
static const u_int stgclear_explain[8] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Appuyez sur le touche \277 pour abandonner la relecture.", (u_int)"Appuyez sur le touche \277 pour afficher l'\262cran suivant. Appuyez sur le touche \301 pour relire.", (u_int)"Appuyez sur le touche \277 pour arr\264ter le jeu.", (u_int)"Appuyez sur le touche \277 pour afficher l'\262cran suivant.",
    (u_int)"Appuyez sur le touche \277 pour afficher l'\262cran suivant.", (u_int)"Appuyez sur le touche \277 pour afficher la bataille suivante.", (u_int)"Appuyez sur le touche \277.", (u_int)"Appuyez sur le touche \277 pour arr\264ter le jeu."
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Wiederholung abbrechen: \277-Taste dr|cken.", (u_int)"Weiter zum n{chsten Bildschirm: \277-Taste dr|cken. Informationen erneut abspielen: \301-Taste dr|cken.", (u_int)"Spiel beenden: \277-Taste dr|cken.", (u_int)"N{chster Bildschirm: \277-Taste dr|cken.",
    (u_int)"N{chster Bildschirm: \277-Taste dr|cken.", (u_int)"N{chste Schlacht: \277-Taste dr|cken.", (u_int)"Bitte dr|cken Sie \277-Taste.", (u_int)"Spiel beenden: \277-Taste dr|cken."
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)"Skip the replay by pressing the \277 button.", (u_int)"Advance to the next screen by pressing the \277 button. Replay the review by pressing the \301 button.", (u_int)"End the game by pressing the \277 button.", (u_int)"Advance to the next screen by pressing the \277 button.",
    (u_int)"Advance to the next screen by pressing the \277 button.", (u_int)"Advance to the next Battle by pressing the \277 button.", (u_int)"Please press the \277 button.", (u_int)"End the game by pressing the \277 button."
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Skip the replay by pressing the | button.", (u_int)"Advance to the next screen by pressing the | button. Replay the review by pressing the ~ button.", (u_int)"End the game by pressing the | button.", (u_int)"Advance to the next screen by pressing the | button.",
    (u_int)"Advance to the next screen by pressing the | button.", (u_int)"Advance to the next Battle by pressing the | button.", (u_int)"Please press the | button.", (u_int)"End the game by pressing the | button."
#else
    (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203\212\203v\203\214\203C\202\360\203X\203L\203b\203v\202\305\202\253\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B\201\242\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203\212\203v\203\214\203C\202\360\214J\202\350\225\324\202\265\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203Q\201[\203\200\202\360\217I\227\271\202\265\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B",
    (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\220\355\217\352\202\311\220i\202\335\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203Q\201[\203\200\202\360\217I\227\271\202\265\202\334\202\267\201B"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 20 B */
static char *const cl0_moji[5] = {
#if DW2_REGION == DW2_REGION_FR
    "Moral g\262n\262ral", "Officier d'unit\262", "Moral", "Moral",
    "Officier d'unit\262"
#elif DW2_REGION == DW2_REGION_DE
    "Kampfmoral gesamt", "Offizier der Einheit", "Kampfmoral", "Kampfmoral",
    "Offizier der Einheit"
#elif DW2_REGION >= DW2_REGION_US
    "Overall morale", "Unit Officer", "Morale", "Morale",
    "Unit Officer"
#else
    "\221S\214R\216m\213C", "\214R\222c\222\267", "\216m\213C", "\216m\213C",
    "\214R\222c\222\267"
#endif
};
#else
/* .rodata 20 B */
static const u_int cl0_moji[5] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Moral g\262n\262ral", (u_int)"Officier d'unit\262", (u_int)"Moral", (u_int)"Moral",
    (u_int)"Officier d'unit\262"
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Kampfmoral gesamt", (u_int)"Offizier der Einheit", (u_int)"Kampfmoral", (u_int)"Kampfmoral",
    (u_int)"Offizier der Einheit"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Overall morale", (u_int)"Unit Officer", (u_int)"Morale", (u_int)"Morale",
    (u_int)"Unit Officer"
#else
    (u_int)"\221S\214R\216m\213C", (u_int)"\214R\222c\222\267", (u_int)"\216m\213C", (u_int)"\216m\213C",
    (u_int)"\214R\222c\222\267"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 56 B */
static char *const cl1_moji[14] = {
#if DW2_REGION == DW2_REGION_FR
    "Points", "Nb \262lim.", "Adversaires de taille", "TEMPS UTILISE",
    "SPECIAL", "Points", " ", "0000",
    "0000", "0000", "00' 00", "0000",
#elif DW2_REGION == DW2_REGION_DE
    "Punkte", "Anzahl K.O.s", "W|rdige Gegner", "ZEIT",
    "SPEZIAL", "Punkte", " ", "0000",
    "0000", "0000", "00' 00", "0000",
#elif DW2_REGION >= DW2_REGION_US
    "Points", "K.O. Count", "Worthy Opponents", "CLEAR TIME",
    "SPECIAL", "Points", " ", "0000",
    "0000", "0000", "00' 00", "0000",
#else
    "\225\220\214M\203|\203C\203\223\203g", "\202j\201D\202n\201D\202b\202n\202t\202m\202s", "\220S\202\311\216c\202\351\215D\223G\216\350\202\275\202\277", "\202b\202k\202d\202`\202q\201@\202s\202h\202l\202d",
    "\202r\202o\202d\202b\202h\202`\202k", "\212l\223\276\225\220\214M\203|\203C\203\223\203g", "\220l", "0000",
    "0000", "0000", "00\201f00", "0000",
#endif
    "0000", "00000"
};
#else
/* .rodata 56 B */
static const u_int cl1_moji[14] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Points", (u_int)"Nb \262lim.", (u_int)"Adversaires de taille", (u_int)"TEMPS UTILISE",
    (u_int)"SPECIAL", (u_int)"Points", (u_int)" ", (u_int)"0000",
    (u_int)"0000", (u_int)"0000", (u_int)"00' 00", (u_int)"0000",
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Punkte", (u_int)"Anzahl K.O.s", (u_int)"W|rdige Gegner", (u_int)"ZEIT",
    (u_int)"SPEZIAL", (u_int)"Punkte", (u_int)" ", (u_int)"0000",
    (u_int)"0000", (u_int)"0000", (u_int)"00' 00", (u_int)"0000",
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Points", (u_int)"K.O. Count", (u_int)"Worthy Opponents", (u_int)"CLEAR TIME",
    (u_int)"SPECIAL", (u_int)"Points", (u_int)" ", (u_int)"0000",
    (u_int)"0000", (u_int)"0000", (u_int)"00' 00", (u_int)"0000",
#else
    (u_int)"\225\220\214M\203|\203C\203\223\203g", (u_int)"\202j\201D\202n\201D\202b\202n\202t\202m\202s", (u_int)"\220S\202\311\216c\202\351\215D\223G\216\350\202\275\202\277", (u_int)"\202b\202k\202d\202`\202q\201@\202s\202h\202l\202d",
    (u_int)"\202r\202o\202d\202b\202h\202`\202k", (u_int)"\212l\223\276\225\220\214M\203|\203C\203\223\203g", (u_int)"\220l", (u_int)"0000",
    (u_int)"0000", (u_int)"0000", (u_int)"00\201f00", (u_int)"0000",
#endif
    (u_int)"0000", (u_int)"00000"
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 36 B */
static char *const cl2_moji[9] = {
#if DW2_REGION == DW2_REGION_FR
    "Points", "Classe", "Gardes", "Nombre",
    "Classe", "Titre", " ", "000000",
#elif DW2_REGION == DW2_REGION_DE
    "Punkte", "Klasse", "Wachen", "Anzahl",
    "Klasse", "Titel", " ", "000000",
#elif DW2_REGION >= DW2_REGION_US
    "Points", "Class", "Guards", "Number",
    "Class", "Title", " ", "000000",
#else
    "\225\220\214M", "\212K\213\211", "\214\354\211q\225\272", "\220l\220\224",
    "\212K\213\211", "\217\314\215\206", "\220l", "000000",
#endif
    "0"
};
#else
/* .rodata 36 B */
static const u_int cl2_moji[9] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"Points", (u_int)"Classe", (u_int)"Gardes", (u_int)"Nombre",
    (u_int)"Classe", (u_int)"Titre", (u_int)" ", (u_int)"000000",
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Punkte", (u_int)"Klasse", (u_int)"Wachen", (u_int)"Anzahl",
    (u_int)"Klasse", (u_int)"Titel", (u_int)" ", (u_int)"000000",
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Points", (u_int)"Class", (u_int)"Guards", (u_int)"Number",
    (u_int)"Class", (u_int)"Title", (u_int)" ", (u_int)"000000",
#else
    (u_int)"\225\220\214M", (u_int)"\212K\213\211", (u_int)"\214\354\211q\225\272", (u_int)"\220l\220\224",
    (u_int)"\212K\213\211", (u_int)"\217\314\215\206", (u_int)"\220l", (u_int)"000000",
#endif
    (u_int)"0"
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 16 B */
static char *const cl3_moji[4] = {
#if DW2_REGION == DW2_REGION_FR
    "H\262ros", "Officier", "Points", "Nb \262lim."
#elif DW2_REGION == DW2_REGION_DE
    "Helden", "Offizier", "Punkte", "Anzahl K.O.s"
#elif DW2_REGION >= DW2_REGION_US
    "Heroes", "Officer", "Points", "K.O. Count"
#else
    "\226\263\221o\217\\\214\206", "\225\220\217\253", "\225\220\214M", "\202j\201D\202n\201D"
#endif
};
#else
/* .rodata 16 B */
static const u_int cl3_moji[4] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)"H\262ros", (u_int)"Officier", (u_int)"Points", (u_int)"Nb \262lim."
#elif DW2_REGION == DW2_REGION_DE
    (u_int)"Helden", (u_int)"Offizier", (u_int)"Punkte", (u_int)"Anzahl K.O.s"
#elif DW2_REGION >= DW2_REGION_US
    (u_int)"Heroes", (u_int)"Officer", (u_int)"Points", (u_int)"K.O. Count"
#else
    (u_int)"\226\263\221o\217\\\214\206", (u_int)"\225\220\217\253", (u_int)"\225\220\214M", (u_int)"\202j\201D\202n\201D"
#endif
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 12 B */
static char *const cl3_data[3] = {
    "00", "00000", "0000"
};
#else
/* .rodata 12 B */
static const u_int cl3_data[3] = {
    (u_int)"00", (u_int)"00000", (u_int)"0000"
};
#endif
/* .sdata 8 B */
static u_int cl0_leader_xy[2] = {
#if DW2_REGION >= DW2_REGION_US
    0x00920000, 0x009201d2
#else
    0x00920018, 0x00920226
#endif
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
static u_int cl0buf[2] __attribute__((aligned(16))) = {
    0
};
#else
static u_int cl0buf[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
static u_int cl1buf[2] __attribute__((aligned(16))) = {
    0
};
#else
static u_int cl1buf[1] = {
    0
};
#endif
/* .sdata 8 B */
static u_int cl2_data_max[2] = {
    0x0001869f, 0x00000008
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
static u_int cl2buf[2] __attribute__((aligned(16))) = {
    0
};
#else
static u_int cl2buf[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
static u_int cl3buf[2] __attribute__((aligned(16))) = {
    0
};
#else
static u_int cl3buf[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int stgclear_unit[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int stgclear_unit[1] = {
    0
};
#endif
