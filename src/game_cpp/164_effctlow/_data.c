/* Data of 164_effctlow.cpp (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _bPCRTCBlur[1];
static u_char _pgsDBuff[4];
static u_char _uiFrameNum[4];
static u_char sSysDisp1[32];

/* 0x3bca1c .sdata 4 B */
static u_int _bPCRTCBlur[1] = {
    0
};
/* 0x3bcf28 .sbss 4 B, size from next symbol */
static u_char _pgsDBuff[4];
/* 0x3bcf2c .sbss 4 B, size from next symbol */
static u_char _uiFrameNum[4];
/* 0x46e120 .bss 32 B, size from next symbol */
static u_char sSysDisp1[32];
