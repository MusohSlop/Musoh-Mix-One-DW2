/* Data of 007_gmain.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int gBGM_Num[16];
extern u_int gPlayerData[12];
extern u_int gGameMode[1];
extern u_int gGameModeSet[1];
extern u_int gGameModeClear[1];

/* 0x336830 .data 64 B */
static u_int gBGM_Num[16] = {
    0x00000000, 0x00000000, 0x00000001, 0x00000001,
    0x00000002, 0x00000002, 0x00000003, 0x00000003,
    0x00000005, 0x00000004, 0x00000006, 0x00000006,
    0x00000007, 0x00000008, 0x0000000a, 0x00000009
};
/* 0x336870 .data 48 B */
u_int gPlayerData[12] = {
    0
};
/* 0x3bb75c .sdata 4 B */
u_int gGameMode[1] = {
    0
};
/* 0x3bb760 .sdata 4 B */
u_int gGameModeSet[1] = {
    0
};
/* 0x3bb764 .sdata 4 B */
u_int gGameModeClear[1] = {
    0
};
