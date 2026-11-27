/* Data of 291_mpc.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char _ri0_000[];
extern u_char _ri0_001[];
extern u_char _ri0_010[];
extern u_char _ri0_011[];
extern u_char _ri0_100[];
extern u_char _ri0_101[];
extern u_char _ri0_110[];
extern u_char _ri0_111[];
extern u_char _rix_000[];
extern u_char _rix_001[];
extern u_char _rix_010[];
extern u_char _rix_011[];
extern u_char _rix_100[];
extern u_char _rix_101[];
extern u_char _rix_110[];
extern u_char _rix_111[];

static u_int _rix[8];
static u_int _ri0[8];
static u_int _isDirty[10];
extern u_int _showCount[16];
extern u_int _tmpRefBase[1];
extern u_int _trFrameNumberA[1];
extern u_int _tmpRefGOPreset[1];

/* 0x3a2d60 .data 32 B */
static u_int _rix[8] = {
    (u_int)_rix_000, (u_int)_rix_001, (u_int)_rix_010, (u_int)_rix_011,
    (u_int)_rix_100, (u_int)_rix_101, (u_int)_rix_110, (u_int)_rix_111
};
/* 0x3a2d80 .data 32 B */
static u_int _ri0[8] = {
    (u_int)_ri0_000, (u_int)_ri0_001, (u_int)_ri0_010, (u_int)_ri0_011,
    (u_int)_ri0_100, (u_int)_ri0_101, (u_int)_ri0_110, (u_int)_ri0_111
};
/* 0x3a2da0 .data 40 B */
static u_int _isDirty[10] = {
    0x00000001, 0x00000001, 0x00000000, 0x00000000,
    0x00000000, 0x00000001, 0x00000001, 0x00000001,
    0x00000001, 0x00000001
};
/* ext_func.183 (.data, 44 B at 0x3a2dc8): function-local static, defined by its function source */
/* 0x3a2df8 .data 64 B */
u_int _showCount[16] = {
    0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0x00000003, 0x00000002, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000002, 0x00000004, 0x00000000, 0x00000006
};
/* 0x3bccfc .sdata 4 B */
u_int _tmpRefBase[1] = {
    0
};
/* 0x3bcd00 .sdata 4 B */
u_int _trFrameNumberA[1] = {
    0xffffffff
};
/* 0x3bcd04 .sdata 4 B */
u_int _tmpRefGOPreset[1] = {
    0
};
/* tempRefWrap.193 (.sdata, 4 B at 0x3bcd08): function-local static, defined by its function source */
/* tempRefOld.194 (.sdata, 4 B at 0x3bcd0c): function-local static, defined by its function source */
