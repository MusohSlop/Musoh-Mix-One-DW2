/* Data of 249_libmc.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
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

/* .data 16 B */
static u_int __ps2_libinfo__[4] = {
    0x49497350, 0x6d62696c, 0x20202063, 0x30313531
};
/* .sdata 4 B */
static u_int mcRunCmdNo[1] = {
    0
};
/* .sbss 4 B, size from next symbol */
static u_char typeAddr[4];
/* .sbss 4 B, size from next symbol */
static u_char freeAddr[4];
/* .sbss 8 B, size from next symbol */
static u_char formAddr[8];
/* .bss 64 B, size from next symbol */
static u_char mcClientID[64];
/* .bss 64 B, size from next symbol */
static u_char buffFileInfo[64];
/* .bss 48 B, size from next symbol */
static u_char sifParamOrd[48];
/* .bss 1104 B, size from next symbol */
static u_char sifParamFname[1104];
/* .bss 192 B, size from next symbol */
static u_char sifParamNext[192];
/* .bss 4096 B, size from next symbol */
static u_char currentDir[4096];
/* .bss 64 B, size from next symbol */
static u_char retval[64];
