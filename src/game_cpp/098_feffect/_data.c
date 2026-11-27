/* Data of 098_feffect.cpp (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int uiFlushUV[4];
static u_int _nActiveBuff[1];
static u_int _nHalfOffset[1];
static u_int vcRgba[1];
static u_char uiMaskBottom[16];
static u_char uiMaskTop[16];
static u_char uiUV[16];
static u_char uiBordPos[16];

/* 0x39c5b0 .data 16 B */
static u_int uiFlushUV[4] = {
    0x00000000, 0x00000000, 0x00000100, 0x00000100
};
/* 0x3bc87c .sdata 4 B */
static u_int _nActiveBuff[1] = {
    0
};
/* 0x3bc880 .sdata 4 B */
static u_int _nHalfOffset[1] = {
    0
};
/* 0x3bc888 .sdata 4 B */
static u_int vcRgba[1] = {
    0x20808080
};
/* 0x46d770 .bss 16 B, size from next symbol */
static u_char uiMaskBottom[16];
/* 0x46d780 .bss 16 B, size from next symbol */
static u_char uiMaskTop[16];
/* 0x46d790 .bss 16 B, size from next symbol */
static u_char uiUV[16];
/* 0x46d7a0 .bss 16 B, size from next symbol */
static u_char uiBordPos[16];
