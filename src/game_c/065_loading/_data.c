/* Data of 065_loading.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int gNLcnt[1];
static u_char NowLoadDispFunc[4];

/* wwx.189 (.data, 40 B at 0x379450): function-local static, defined by its function source */
/* posx.190 (.data, 40 B at 0x379478): function-local static, defined by its function source */
/* posy.191 (.data, 40 B at 0x3794a0): function-local static, defined by its function source */
/* size.192 (.data, 40 B at 0x3794c8): function-local static, defined by its function source */
/* fcol.193 (.data, 40 B at 0x3794f0): function-local static, defined by its function source */
/* 0x3bc37c .sdata 4 B */
static u_int gNLcnt[1] = {
    0
};
/* 0x3bcec4 .sbss 4 B, size from next symbol */
static u_char NowLoadDispFunc[4];
