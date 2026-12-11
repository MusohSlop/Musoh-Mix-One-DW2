/* Data of 370_sifrpc.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _sceSifInitCheck[1];
static u_char _packet_buffer[2048];
static u_char _free_buffer[2048];
static u_char _free_buffer2[2048];
static u_char _data_table[64];

/* .data 4 B */
static u_int _sceSifInitCheck[1] = {
    0
};
/* .bss 2048 B, size from next symbol */
static u_char _packet_buffer[2048];
/* .bss 2048 B, size from next symbol */
static u_char _free_buffer[2048];
/* .bss 2048 B, size from next symbol */
static u_char _free_buffer2[2048];
/* .bss 64 B, size from next symbol */
static u_char _data_table[64];
