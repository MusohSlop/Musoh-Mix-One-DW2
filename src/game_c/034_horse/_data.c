/* Data of 034_horse.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int horse_model[8];
static u_int horse_tim[8];
extern u_int gModelHorse[16];
extern u_int gHorseMotion[4];
#if DW2_REGION >= DW2_REGION_US
extern u_int gHorseInfo[6144];
extern u_int gHorseInfoBack[6144];
#else
extern u_int gHorseInfo[8192];
extern u_int gHorseInfoBack[8192];
#endif
extern u_int gHorseInfoTop[1];

/* .data 32 B */
static u_int horse_model[8] = {
    0x00001d43, 0x00000045, 0x00000000, 0x00000000,
    0x00001d88, 0x00000045
};
/* .data 32 B */
static u_int horse_tim[8] = {
    0x000005a4, 0x00000012, 0x00000000, 0x00000000,
    0x000005b6, 0x00000012
};
/* .data 64 B */
u_int gModelHorse[16] = {
    0
};
/* .data 16 B */
u_int gHorseMotion[4] = {
    0
};
#if DW2_REGION >= DW2_REGION_US
/* .data 24576 B */
u_int gHorseInfo[6144] = {
#else
/* .data 32768 B */
u_int gHorseInfo[8192] = {
#endif
    0
};
#if DW2_REGION >= DW2_REGION_US
/* .data 24576 B */
u_int gHorseInfoBack[6144] = {
#else
/* .data 32768 B */
u_int gHorseInfoBack[8192] = {
#endif
    0
};
/* .sdata 4 B */
u_int gHorseInfoTop[1] = {
    (u_int)gHorseInfo
};
