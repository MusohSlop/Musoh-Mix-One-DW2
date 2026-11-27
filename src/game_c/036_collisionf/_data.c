/* Data of 036_collisionf.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int radiusVectorS[4];
extern u_int radiusVectorL[4];
static u_int ioEdge[1];
static u_char collAttr[2];
static u_char normalUL[16];

/* 0x3675f0 .data 16 B */
u_int radiusVectorS[4] = {
    0x42480000, 0x00000000, 0x42480000, 0x3f800000
};
/* 0x367600 .data 16 B */
u_int radiusVectorL[4] = {
    0x42c80000, 0x00000000, 0x42c80000, 0x3f800000
};
/* 0x3bb940 .sdata 4 B */
static u_int ioEdge[1] = {
    0
};
/* 0x3bb944 .sdata 2 B */
static u_char collAttr[2] = {
    0x01, 0x00
};
/* 0x4035c0 .bss 16 B, size from next symbol */
static u_char normalUL[16];
