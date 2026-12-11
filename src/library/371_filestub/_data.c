/* Data of 371_filestub.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _fs_init[1];
static u_char _send_data[1088];
static u_char _rcv_data[64];
static u_char _intr_data[144];
static u_char _iob[256];
static u_char _cd[48];

/* .data 4 B */
static u_int _fs_init[1] = {
    0
};
/* .bss 1088 B, size from next symbol */
static u_char _send_data[1088];
/* .bss 64 B, size from next symbol */
static u_char _rcv_data[64];
/* .bss 144 B, size from next symbol */
static u_char _intr_data[144];
/* .bss 256 B, size from next symbol */
static u_char _iob[256];
/* .bss 48 B, size from next symbol */
static u_char _cd[48];
