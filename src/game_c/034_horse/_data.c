/* Data of 034_horse.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int horse_model[8];
static u_int horse_tim[8];
extern u_int gModelHorse[16];
extern u_int gHorseMotion[4];
extern u_int gHorseInfo[8192];
extern u_int gHorseInfoBack[8192];
extern u_int gHorseInfoTop[1];

/* 0x357540 .data 32 B */
static u_int horse_model[8] = {
    0x00001d43, 0x00000045, 0x00000000, 0x00000000,
    0x00001d88, 0x00000045
};
/* 0x357560 .data 32 B */
static u_int horse_tim[8] = {
    0x000005a4, 0x00000012, 0x00000000, 0x00000000,
    0x000005b6, 0x00000012
};
/* 0x357580 .data 64 B */
u_int gModelHorse[16] = {
    0
};
/* 0x3575c0 .data 16 B */
u_int gHorseMotion[4] = {
    0
};
/* 0x3575d0 .data 32768 B */
u_int gHorseInfo[8192] = {
    0
};
/* 0x35f5d0 .data 32768 B */
u_int gHorseInfoBack[8192] = {
    0
};
/* 0x3bb93c .sdata 4 B */
u_int gHorseInfoTop[1] = {
    (u_int)gHorseInfo
};
