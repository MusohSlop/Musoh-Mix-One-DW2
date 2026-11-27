/* Data of 373_eeloadfile.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _bind_check[1];
static u_char _senddata[512];
static u_char cd[64];

/* 0x3a4a4c .data 4 B */
static u_int _bind_check[1] = {
    0xffffffff
};
/* 0x4743c0 .bss 512 B, size from next symbol */
static u_char _senddata[512];
/* 0x4745c0 .bss 64 B, size from next symbol */
static u_char cd[64];
