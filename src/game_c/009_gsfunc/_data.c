/* Data of 009_gsfunc.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;

extern u_char check_chara_coregion[];

static u_int gAtkDataHorse[8];
static u_int gAtkDataHorse2[8];
static u_int gAtkDataInvolve[8];

/* 0x336960 .data 32 B */
static u_int gAtkDataHorse[8] = {
    0x00000000, 0x00008000, 0xff001400, 0x00000000,
    (u_int)check_chara_coregion + 0xec, 0x0b000000
};
/* 0x336980 .data 32 B */
static u_int gAtkDataHorse2[8] = {
    0x00000000, 0x00008100, 0xff000000, 0x00000000,
    0x00110028, 0x0b000000
};
/* 0x3369a0 .data 32 B */
static u_int gAtkDataInvolve[8] = {
    0x00000000, 0x00008100, 0xff000000, 0x00000000,
    0x00110028, 0x0b000000
};
