/* Data of 370_sifrpc.c (JP), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _sceSifInitCheck[1];
static u_char _packet_buffer[2048];
static u_char _free_buffer[2048];
static u_char _free_buffer2[2048];
static u_char _data_table[64];

/* 0x3a4a40 .data 4 B */
static u_int _sceSifInitCheck[1] = {
    0
};
/* 0x472340 .bss 2048 B, size from next symbol */
static u_char _packet_buffer[2048];
/* 0x472b40 .bss 2048 B, size from next symbol */
static u_char _free_buffer[2048];
/* 0x473340 .bss 2048 B, size from next symbol */
static u_char _free_buffer2[2048];
/* 0x473b40 .bss 64 B, size from next symbol */
static u_char _data_table[64];
