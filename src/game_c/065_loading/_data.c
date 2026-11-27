/* Data of 065_loading.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int sym_wwx_189[10] __asm__("wwx.189");
static u_int sym_posx_190[10] __asm__("posx.190");
static u_int sym_posy_191[10] __asm__("posy.191");
static u_int sym_size_192[10] __asm__("size.192");
static u_int sym_fcol_193[10] __asm__("fcol.193");
static u_int gNLcnt[1];
static u_char NowLoadDispFunc[4];

/* 0x379450 .data 40 B */
static u_int sym_wwx_189[10] __asm__("wwx.189") = {
    0x000000c0, 0x00000060, 0x00000040, 0x00000060,
    0x000000a0, 0x00000080, 0x000000a0, 0x00000080,
    0x00000280, 0x000000dc
};
/* 0x379478 .data 40 B */
static u_int sym_posx_190[10] __asm__("posx.190") = {
    0x00000010, 0x000000c0, 0x00000120, 0x00000160,
    0x00000050, 0x00000060, 0x00000190, 0x000001a0,
    0x00000000, 0x00000190
};
/* 0x3794a0 .data 40 B */
static u_int sym_posy_191[10] __asm__("posy.191") = {
    0x00000010, 0x00000040, 0x00000040, 0x00000040,
    0x000000b0, 0x000000f0, 0x000000b0, 0x000000f0,
    0x00000080, 0x00000190
};
/* 0x3794c8 .data 40 B */
static u_int sym_size_192[10] __asm__("size.192") = {
    0x00000020, 0x00000020, 0x00000020, 0x00000020,
    0x00000020, 0x00000040, 0x00000020, 0x00000040,
    0x00000020, 0x00000014
};
/* 0x3794f0 .data 40 B */
static u_int sym_fcol_193[10] __asm__("fcol.193") = {
    0x0000000f, 0x00000002, 0x0000000f, 0x00000001,
    0x00000002, 0x00000002, 0x00000001, 0x00000001,
    0x00000006, 0x00000002
};
/* 0x3bc37c .sdata 4 B */
static u_int gNLcnt[1] = {
    0
};
/* 0x3bcec4 .sbss 4 B, size from next symbol */
static u_char NowLoadDispFunc[4];
