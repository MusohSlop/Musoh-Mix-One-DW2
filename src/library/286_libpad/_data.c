/* Data of 286_libpad.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_char __ps2_libinfo__[14];
static u_int PadStateStr[8];
static u_int ReqStateStr[3];
static u_int isInit[1];
static u_char padsif[80];
static u_char PadData[256];
static u_char buffer[128];

/* .data 14 B */
static u_char __ps2_libinfo__[14] = {
    0x50, 0x73, 0x49, 0x49, 0x6c, 0x69, 0x62, 0x70, 0x61, 0x64, 0x20, 0x20,
    0x31, 0x35
};
/* .data 32 B */
static u_int PadStateStr[8] = {
    (u_int)"DISCONNECT", (u_int)"", (u_int)"FINDCTP1", (u_int)"",
    (u_int)"", (u_int)"EXECCMD", (u_int)"STABLE", (u_int)"ERROR"
};
/* .data 12 B */
static u_int ReqStateStr[3] = {
    (u_int)"COMPLETE", (u_int)"FAILED", (u_int)"BUSY"
};
/* .sdata 4 B */
static u_int isInit[1] = {
    0
};
/* .bss 80 B, size from next symbol */
static u_char padsif[80];
/* .bss 256 B, size from next symbol */
static u_char PadData[256];
/* .bss 128 B, size from next symbol */
static u_char buffer[128];
