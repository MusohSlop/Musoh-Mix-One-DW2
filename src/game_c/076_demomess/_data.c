/* Data of 076_demomess.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int DMesCharaData[9];
static u_int DMesXYPos[18];
static u_char DMesTimer[4];
static u_char DMesPktFont[3776];

/* 0x383de0 .data 36 B */
static u_int DMesCharaData[9] = {
    0x0000001a, 0x0000001f, 0x0000001d, 0x00000012,
    0x0000001d, 0x0000001e, 0x0000000b, 0x0000001c,
    0x0000001e
};
/* 0x383e08 .data 72 B */
static u_int DMesXYPos[18] = {
    0x000000c8, 0x000000ec, 0x000000e0, 0x000000ec,
    0x000000f8, 0x000000ec, 0x00000110, 0x000000ec,
    0x00000140, 0x000000ec, 0x00000158, 0x000000ec,
    0x00000170, 0x000000ec, 0x00000188, 0x000000ec,
    0x000001a0, 0x000000ec
};
/* 0x3bcecc .sbss 4 B, size from next symbol */
static u_char DMesTimer[4];
/* 0x4653b0 .bss 3776 B, size from next symbol */
static u_char DMesPktFont[3776];
