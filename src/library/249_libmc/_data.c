/* Data of 249_libmc.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int __ps2_libinfo__[4];
static u_int mcRunCmdNo[1];
static u_char typeAddr[4];
static u_char freeAddr[4];
static u_char formAddr[8];
static u_char mcClientID[64];
static u_char buffFileInfo[64];
static u_char sifParamOrd[48];
static u_char sifParamFname[1104];
static u_char sifParamNext[192];
static u_char currentDir[4096];
static u_char retval[64];

/* 0x3a2538 .data 16 B */
static u_int __ps2_libinfo__[4] = {
    0x49497350, 0x6d62696c, 0x20202063, 0x30313531
};
/* 0x3bcac4 .sdata 4 B */
static u_int mcRunCmdNo[1] = {
    0
};
/* 0x3bcf30 .sbss 4 B, size from next symbol */
static u_char typeAddr[4];
/* 0x3bcf34 .sbss 4 B, size from next symbol */
static u_char freeAddr[4];
/* 0x3bcf38 .sbss 8 B, size from next symbol */
static u_char formAddr[8];
/* 0x46f380 .bss 64 B, size from next symbol */
static u_char mcClientID[64];
/* 0x46f3c0 .bss 64 B, size from next symbol */
static u_char buffFileInfo[64];
/* 0x46f400 .bss 48 B, size from next symbol */
static u_char sifParamOrd[48];
/* 0x46f430 .bss 1104 B, size from next symbol */
static u_char sifParamFname[1104];
/* 0x46f880 .bss 192 B, size from next symbol */
static u_char sifParamNext[192];
/* 0x46f940 .bss 4096 B, size from next symbol */
static u_char currentDir[4096];
/* 0x470940 .bss 64 B, size from next symbol */
static u_char retval[64];
