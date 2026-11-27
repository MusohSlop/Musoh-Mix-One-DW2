/* Data of 031_vu0lib.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int gZeroVector[4];
extern u_int gZeroVector1[4];
extern u_int gUnitMatrix[16];

/* 0x355160 .data 16 B */
u_int gZeroVector[4] = {
    0
};
/* 0x355170 .data 16 B */
u_int gZeroVector1[4] = {
    0x00000000, 0x00000000, 0x00000000, 0x3f800000
};
/* 0x355180 .data 64 B */
u_int gUnitMatrix[16] = {
    0x3f800000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x3f800000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000
};
