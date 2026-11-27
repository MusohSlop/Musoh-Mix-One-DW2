/* Data of 040_cobcon.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int cobjFile[32];
extern u_int pCobjHeapHead[1];
extern u_int pCobjHeap[1];
extern u_int pCobjHead[1];
extern u_int pCobjTail[1];

/* 0x3676d0 .data 128 B */
static u_int cobjFile[32] = {
    0x00006ff3, 0x00000094, 0x00000000, 0x00000000,
    0x00005632, 0x00000042, 0x00000000, 0x00000000,
    0x00009895, 0x000000d3, 0x00000000, 0x00000000,
    0x0000a59a, 0x00000038, 0x00000000, 0x00000000,
    0x000087ff, 0x0000005c, 0x00000000, 0x00000000,
    0x00006322, 0x000000bb, 0x00000000, 0x00000000,
    0x0000b129, 0x0000007f, 0x00000000, 0x00000000,
    0x00007cb8, 0x00000089
};
/* 0x3bb978 .sdata 4 B */
u_int pCobjHeapHead[1] = {
    0
};
/* 0x3bb97c .sdata 4 B */
u_int pCobjHeap[1] = {
    0
};
/* 0x3bb980 .sdata 4 B */
u_int pCobjHead[1] = {
    0
};
/* 0x3bb984 .sdata 4 B */
u_int pCobjTail[1] = {
    0
};
