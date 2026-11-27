/* Data of 352_locale.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int __mb_cur_max[1];
static u_int lc_ctype[2];
static u_int last_lc_ctype[6];
static const u_int lconv[12];

/* 0x3a4a08 .data 4 B */
u_int __mb_cur_max[1] = {
    0x00000001
};
/* 0x3a4a10 .data 8 B, size from next symbol */
static u_int lc_ctype[2] = {
    0x00000043
};
/* lc_ctype.3 (.data, 8 B at 0x3a4a10): function-local static, defined by its function source */
/* 0x3a4a18 .data 24 B, size from next symbol */
static u_int last_lc_ctype[6] = {
    0x00000043, 0x00000000, 0x49497350, 0x6b62696c,
    0x6c6e7265, 0x30313531
};
/* last_lc_ctype.4 (.data, 8 B at 0x3a4a18): function-local static, defined by its function source */
/* 0x3b9728 .rodata 48 B */
static const u_int lconv[12] = {
    (u_int)".", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", (u_int)"", (u_int)"",
    (u_int)"", (u_int)"", 0x7f7f7f7f, 0x7f7f7f7f
};
