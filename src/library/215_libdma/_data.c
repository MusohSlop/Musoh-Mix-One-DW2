/* Data of 215_libdma.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int dch[10];
static u_char __ps2_libinfo__[14];
static u_int isclr[10];
static u_char ststbl[10];
static u_char stdtbl[10];
static u_char mfdtbl[10];
extern u_int sceDmaCurrentEnv[5];
extern u_int sceDmaDebugMode[1];

/* 0x3a23e0 .data 40 B */
u_int dch[10] = {
    0x10008000, 0x10009000, 0x1000a000, 0x1000b000,
    0x1000b400, 0x1000c000, 0x1000c400, 0x1000c800,
    0x1000d000, 0x1000d400
};
/* 0x3a2408 .data 14 B */
static u_char __ps2_libinfo__[14] = {
    0x50, 0x73, 0x49, 0x49, 0x6c, 0x69, 0x62, 0x64, 0x6d, 0x61, 0x20, 0x20,
    0x31, 0x35
};
/* 0x3a2418 .data 40 B */
static u_int isclr[10] = {
    0x00000001, 0x00000001, 0x00000001, 0x00000001,
    0x00000001, 0x00000000, 0x00000000, 0x00000000,
    0x00000001, 0x00000001
};
/* 0x3a2440 .data 10 B */
static u_char ststbl[10] = {
    0x00, 0x00, 0x00, 0x03, 0x00, 0x01, 0x00, 0x00, 0x02, 0x00
};
/* 0x3a2450 .data 10 B */
static u_char stdtbl[10] = {
    0x00, 0x01, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00
};
/* 0x3a2460 .data 10 B */
static u_char mfdtbl[10] = {
    0x00, 0x02, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
/* 0x3a2470 .data 20 B */
u_int sceDmaCurrentEnv[5] = {
    0
};
/* 0x3bcac0 .sdata 4 B */
u_int sceDmaDebugMode[1] = {
    0
};
