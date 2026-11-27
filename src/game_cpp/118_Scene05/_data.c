/* Data of 118_Scene05.cpp (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _nWeaponHitFrame[6];
static u_char _nHitCnt[4];
static u_char pModelData[32];

/* 0x39d7d8 .data 24 B */
static u_int _nWeaponHitFrame[6] = {
    0x00000048, 0x00000064, 0x00000068, 0x0000006d,
    0x00000071, 0x00000086
};
/* 0x3bcf14 .sbss 4 B, size from next symbol */
static u_char _nHitCnt[4];
/* 0x46e070 .bss 32 B, size from next symbol */
static u_char pModelData[32];
