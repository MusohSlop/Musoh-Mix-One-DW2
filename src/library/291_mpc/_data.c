/* Data of 291_mpc.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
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

/* .data 32 B */
static u_int _rix[8] = {
    (u_int)_rix_000, (u_int)_rix_001, (u_int)_rix_010, (u_int)_rix_011,
    (u_int)_rix_100, (u_int)_rix_101, (u_int)_rix_110, (u_int)_rix_111
};
/* .data 32 B */
static u_int _ri0[8] = {
    (u_int)_ri0_000, (u_int)_ri0_001, (u_int)_ri0_010, (u_int)_ri0_011,
    (u_int)_ri0_100, (u_int)_ri0_101, (u_int)_ri0_110, (u_int)_ri0_111
};
/* .data 40 B */
static u_int _isDirty[10] = {
    0x00000001, 0x00000001, 0x00000000, 0x00000000,
    0x00000000, 0x00000001, 0x00000001, 0x00000001,
    0x00000001, 0x00000001
};
/* ext_func.183 (.data, 44 B): function-local static, defined by its function source */
/* .data 64 B */
u_int _showCount[16] = {
    0x00000002, 0x00000000, 0x00000002, 0x00000000,
    0x00000002, 0x00000003, 0x00000002, 0x00000003,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000002, 0x00000004, 0x00000000, 0x00000006
};
/* .sdata 4 B */
u_int _tmpRefBase[1] = {
    0
};
/* .sdata 4 B */
u_int _trFrameNumberA[1] = {
    0xffffffff
};
/* .sdata 4 B */
u_int _tmpRefGOPreset[1] = {
    0
};
/* tempRefWrap.193 (.sdata, 4 B): function-local static, defined by its function source */
/* tempRefOld.194 (.sdata, 4 B): function-local static, defined by its function source */
