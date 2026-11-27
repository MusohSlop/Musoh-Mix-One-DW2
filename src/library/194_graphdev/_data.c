/* Data of 194_graphdev.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_char __ps2_libinfo__[14];
extern u_char sceGsInterMode[2];
extern u_char sceGsOutMode[2];
extern u_char sceGsFFMode[2];
extern u_char sceGsVersion[2];
extern u_int sceGsVSCfunc[1];
extern u_int sceGsVSCid[1];

/* 0x3a23a0 .data 14 B */
static u_char __ps2_libinfo__[14] = {
    0x50, 0x73, 0x49, 0x49, 0x6c, 0x69, 0x62, 0x67, 0x72, 0x61, 0x70, 0x68,
    0x31, 0x35
};
/* 0x3bcab0 .sdata 2 B */
u_char sceGsInterMode[2] = {
    0x01, 0x00
};
/* 0x3bcab2 .sdata 2 B */
u_char sceGsOutMode[2] = {
    0x02, 0x00
};
/* 0x3bcab4 .sdata 2 B */
u_char sceGsFFMode[2] = {
    0x01, 0x00
};
/* 0x3bcab6 .sdata 2 B */
u_char sceGsVersion[2] = {
    0x03, 0x00
};
/* 0x3bcab8 .sdata 4 B */
u_int sceGsVSCfunc[1] = {
    0
};
/* 0x3bcabc .sdata 4 B */
u_int sceGsVSCid[1] = {
    0
};
