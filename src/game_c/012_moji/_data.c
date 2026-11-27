/* Data of 012_moji.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int Wides[3];
extern u_int CharBuff[6408];
extern u_int Cbp[1];
static u_char Sp_cnt[4];
static u_char Now_x[4];
static u_char Now_y[4];
static u_char Now_wide[4];

/* 0x336c20 .data 12 B */
static u_int Wides[3] = {
    0x00000020, 0x00000020, 0x00000010
};
/* 0x336c30 .data 25632 B */
u_int CharBuff[6408] = {
    0
};
/* 0x3bb774 .sdata 4 B */
u_int Cbp[1] = {
    0
};
/* 0x3bcda4 .sbss 4 B, size from next symbol */
static u_char Sp_cnt[4];
/* 0x3bcda8 .sbss 4 B, size from next symbol */
static u_char Now_x[4];
/* 0x3bcdac .sbss 4 B, size from next symbol */
static u_char Now_y[4];
/* 0x3bcdb0 .sbss 4 B, size from next symbol */
static u_char Now_wide[4];
