/* Data of 005_texture.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int game_gulTexData[400];
extern u_int csel_gulTexData[360];
extern u_int ending_gulTexData[24];
extern u_int main_gulClutData[5760];
extern u_int ending_gulClutData[2368];
extern u_int gulTexData[1];
extern u_int gulClutData[1];
static u_char tex_buff_num[8];
static u_char clut_buff_num[4];
static u_char LoadImageEnv[96];

/* 0x32dcf0 .data 1600 B */
u_int game_gulTexData[400] = {
    0
};
/* 0x32e330 .data 1440 B */
u_int csel_gulTexData[360] = {
    0
};
/* 0x32e8d0 .data 96 B */
u_int ending_gulTexData[24] = {
    0
};
/* 0x32e930 .data 23040 B */
u_int main_gulClutData[5760] = {
    0
};
/* 0x334330 .data 9472 B */
u_int ending_gulClutData[2368] = {
    0
};
/* 0x3bb730 .sdata 4 B */
u_int gulTexData[1] = {
    0
};
/* 0x3bb734 .sdata 4 B */
u_int gulClutData[1] = {
    0
};
/* 0x3bcd90 .sbss 8 B, size from next symbol */
static u_char tex_buff_num[8];
/* 0x3bcda0 .sbss 4 B, size from next symbol */
static u_char clut_buff_num[4];
/* 0x3bd4e0 .bss 96 B, size from next symbol */
static u_char LoadImageEnv[96];
