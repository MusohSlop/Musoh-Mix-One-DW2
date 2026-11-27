/* Data of 371_filestub.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _fs_init[1];
static u_char _send_data[1088];
static u_char _rcv_data[64];
static u_char _intr_data[144];
static u_char _iob[256];
static u_char _cd[48];

/* 0x3a4a44 .data 4 B */
static u_int _fs_init[1] = {
    0
};
/* 0x473b80 .bss 1088 B, size from next symbol */
static u_char _send_data[1088];
/* 0x473fc0 .bss 64 B, size from next symbol */
static u_char _rcv_data[64];
/* 0x474000 .bss 144 B, size from next symbol */
static u_char _intr_data[144];
/* 0x474090 .bss 256 B, size from next symbol */
static u_char _iob[256];
/* 0x474190 .bss 48 B, size from next symbol */
static u_char _cd[48];
