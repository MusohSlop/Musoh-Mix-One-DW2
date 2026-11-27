/* Data of 078_timedisp.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int TDspCharaData[8];
static u_char TDspMode[4];
static u_char TDspTime[4];
static u_char TDspPktFont[3360];

/* 0x383eb0 .data 32 B */
static u_int TDspCharaData[8] = {
    0x0000000a, 0x0000001e, 0x00000013, 0x00000017,
    0x0000000f, 0x0000000a, 0x0000001f, 0x0000001a
};
/* 0x3bced8 .sbss 4 B, size from next symbol */
static u_char TDspMode[4];
/* 0x3bcedc .sbss 4 B, size from next symbol */
static u_char TDspTime[4];
/* 0x466780 .bss 3360 B, size from next symbol */
static u_char TDspPktFont[3360];
