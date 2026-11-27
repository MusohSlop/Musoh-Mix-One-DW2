/* Data of 068_stgclear.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   cl1_mj_xy+0x0: pointer to static unit_buff of 017_minimap.c (+0x10168)
 *   cl2_mj_xy+0x6c: pointer to static _arsStgEfctBuff of 063_evefcty.c (+0x8cc8)
 *   cl3_mj_xy+0x0: pointer to static group_buff of 017_minimap.c (+0xdcd8)
 */

extern u_char KPutsTbfSpace[];
extern u_char _start[];

static u_int cl0_mj_xy[21];
static u_int cl0_g_xy[8];
static u_int cl0_star_xy[9];
static u_int cl1_mj_xy[42];
static u_int cl1_data_max[7];
static u_int cl1_xy[];
static u_int cl2_mj_xy[39];
static u_int cl2_g_xy[];
static u_int cl3_mj_xy[24];
static u_int cl3_data_max[3];
static u_int WinPoseRotY[28];
static const u_int stgclear_explain[8];
static const u_int cl0_moji[5];
static const u_int cl1_moji[14];
static const u_int cl2_moji[9];
static const u_int cl3_moji[4];
static const u_int cl3_data[3];
static u_int cl0_leader_xy[2];
static u_int cl0buf[1];
static u_int cl1buf[1];
static u_int cl2_data_max[2];
static u_int cl2buf[1];
static u_int cl3buf[1];
extern u_int stgclear_unit[1];

/* 0x382a00 .data 84 B */
static u_int cl0_mj_xy[21] = {
    0x00480120, 0x00100040, 0x000b000f, 0x00800021,
    0x00100030, 0x0001000f, 0x00800068, 0x00100020,
    0x000b000f, 0x008001f8, 0x00100020, 0x000b000f,
    0x0080022e, 0x00100030, 0x0001000f, 0x00500018,
    (u_int)_start + 0x58, 0x0005000f, 0x00500208, (u_int)_start + 0x58,
    0x0004000f
};
/* 0x382a60 .data 32 B */
static u_int cl0_g_xy[8] = {
    0x00780010, 0x007a00a0, 0x00780270, 0x007a01e0,
    0x005c0140, 0x006400e8, 0x005c0140, 0x00640198
};
/* 0x382a80 .data 36 B */
static u_int cl0_star_xy[9] = {
    0x0098005c, 0x00a00064, 0x00c002f0, 0x00d00300,
    0x021c0026, 0x02240098, 0x02f000a0, 0x030000c0,
    (u_int)KPutsTbfSpace + 0x40
};
/* 0x382ab0 .data 168 B */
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
};
/* 0x382b60 .data 28 B */
static u_int cl1_data_max[7] = {
    0x0000270f, 0x0000270f, 0x0000270f, 0x0000176f,
    0x000007d0, 0x0000270f, 0x0001869f
};
/* 0x382b80 .data 8 B */
static u_int cl1_xy[] = {
    0x01400018, 0x01420190
};
/* 0x382b90 .data 156 B */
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
};
/* 0x382c30 .data 8 B */
static u_int cl2_g_xy[] = {
    0x00c40018, 0x00c60190
};
/* 0x382c40 .data 96 B */
static u_int cl3_mj_xy[24] = {
    0x003e0018, 0x00180060, 0x0002000f, 0x005c0040,
    0x00120024, 0x0001000f, 0x005c00a4, 0x00120024,
    0x000a000f, 0x005c0114, 0x00120048, 0x000e000f,
    0x00740010, 0x00140028, 0x000b000f, 0x00700040,
    0x00180048, 0x000f000f, 0x007400a4, 0x00140064,
    0x000f000f, 0x00740114, 0x00140050, 0x000f000f
};
/* 0x382ca0 .data 12 B */
static u_int cl3_data_max[3] = {
    0x0000000a, 0x0001869f, 0x0000270f
};
/* 0x382cb0 .data 112 B */
static u_int WinPoseRotY[28] = {
    0x00000000, 0x3f137207, 0xbe44980a, 0x3f0a8264,
    0x3fac0508, 0x3e97e9d9, 0xbe32b8c3, 0x3f25514e,
    0x3f137207, 0x3e860a92, 0x3f88467b, 0x00000000,
    0xbf060a92, 0xbe0efa35, 0x3f1c61ab, 0x3f490fdb,
    0x3e20d97c, 0x00000000, 0xbf0192c0, 0xbe685697,
    0x00000000, 0x00000000, 0xbe20d97c, 0x3e44980a,
    0x3e44980a, 0x3e20d97c
};
/* snum.291 (.data, 12 B at 0x382d20): function-local static, defined by its function source */
/* 0x3b2f10 .rodata 32 B */
static const u_int stgclear_explain[8] = {
    (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203\212\203v\203\214\203C\202\360\203X\203L\203b\203v\202\305\202\253\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B\201\242\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203\212\203v\203\214\203C\202\360\214J\202\350\225\324\202\265\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203Q\201[\203\200\202\360\217I\227\271\202\265\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B",
    (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\211\346\226\312\202\311\220i\202\335\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\216\237\202\314\220\355\217\352\202\311\220i\202\335\202\334\202\267\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B", (u_int)"\201\233\203{\203^\203\223\202\360\211\237\202\267\202\306\201A\203Q\201[\203\200\202\360\217I\227\271\202\265\202\334\202\267\201B"
};
/* 0x3b3050 .rodata 20 B */
static const u_int cl0_moji[5] = {
    (u_int)"\221S\214R\216m\213C", (u_int)"\214R\222c\222\267", (u_int)"\216m\213C", (u_int)"\216m\213C",
    (u_int)"\214R\222c\222\267"
};
/* 0x3b3080 .rodata 56 B */
static const u_int cl1_moji[14] = {
    (u_int)"\225\220\214M\203|\203C\203\223\203g", (u_int)"\202j\201D\202n\201D\202b\202n\202t\202m\202s", (u_int)"\220S\202\311\216c\202\351\215D\223G\216\350\202\275\202\277", (u_int)"\202b\202k\202d\202`\202q\201@\202s\202h\202l\202d",
    (u_int)"\202r\202o\202d\202b\202h\202`\202k", (u_int)"\212l\223\276\225\220\214M\203|\203C\203\223\203g", (u_int)"\220l", (u_int)"0000",
    (u_int)"0000", (u_int)"0000", (u_int)"00\201f00", (u_int)"0000",
    (u_int)"0000", (u_int)"00000"
};
/* 0x3b3140 .rodata 36 B */
static const u_int cl2_moji[9] = {
    (u_int)"\225\220\214M", (u_int)"\212K\213\211", (u_int)"\214\354\211q\225\272", (u_int)"\220l\220\224",
    (u_int)"\212K\213\211", (u_int)"\217\314\215\206", (u_int)"\220l", (u_int)"000000",
    (u_int)"0"
};
/* 0x3b3170 .rodata 16 B */
static const u_int cl3_moji[4] = {
    (u_int)"\226\263\221o\217\\\214\206", (u_int)"\225\220\217\253", (u_int)"\225\220\214M", (u_int)"\202j\201D\202n\201D"
};
/* 0x3b31a0 .rodata 12 B */
static const u_int cl3_data[3] = {
    (u_int)"00", (u_int)"00000", (u_int)"0000"
};
/* 0x3bc660 .sdata 8 B */
static u_int cl0_leader_xy[2] = {
    0x00920018, 0x00920226
};
/* 0x3bc668 .sdata 4 B */
static u_int cl0buf[1] = {
    0
};
/* 0x3bc68c .sdata 4 B */
static u_int cl1buf[1] = {
    0
};
/* 0x3bc6d0 .sdata 8 B */
static u_int cl2_data_max[2] = {
    0x0001869f, 0x00000008
};
/* 0x3bc6d8 .sdata 4 B */
static u_int cl2buf[1] = {
    0
};
/* 0x3bc6ec .sdata 4 B */
static u_int cl3buf[1] = {
    0
};
/* 0x3bc6f0 .sdata 4 B */
u_int stgclear_unit[1] = {
    0
};
