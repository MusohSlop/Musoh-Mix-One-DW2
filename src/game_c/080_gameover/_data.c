/* Data of 080_gameover.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int GOverTexInfo[8];
static u_char GOver_Pkt[448];

/* 0x383fd0 .data 32 B */
static u_int GOverTexInfo[8] = {
    0x00000000, 0xfffffff8, 0x00000000, 0x00000000,
    0x00000280, 0x000001c0
};
/* 0x46bdf0 .bss 448 B, size from next symbol */
static u_char GOver_Pkt[448];
