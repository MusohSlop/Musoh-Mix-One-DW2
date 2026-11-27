/* Data of 372_iopheap.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _bind[1];
static u_char cd[64];
static u_char rdata[64];
static u_char _aih_data[64];
static u_char _fih_data[64];
static u_char _lih_data[256];

/* 0x3a4a48 .data 4 B */
static u_int _bind[1] = {
    0xffffffff
};
/* 0x4741c0 .bss 64 B, size from next symbol */
static u_char cd[64];
/* 0x474200 .bss 64 B, size from next symbol */
static u_char rdata[64];
/* 0x474240 .bss 64 B, size from next symbol */
static u_char _aih_data[64];
/* 0x474280 .bss 64 B, size from next symbol */
static u_char _fih_data[64];
/* 0x4742c0 .bss 256 B, size from next symbol */
static u_char _lih_data[256];
