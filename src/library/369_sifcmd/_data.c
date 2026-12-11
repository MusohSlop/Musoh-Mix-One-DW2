/* Data of 369_sifcmd.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_char _packet_buffer[128];
static u_char _send_buffer[64];
static u_char _csdata[20];
static u_char sif0_handleid[4];
static u_char _data_table[40];
static u_char _sys_buffer[256];
static u_char soft_reg[128];

/* .bss 128 B, size from next symbol */
static u_char _packet_buffer[128];
/* .bss 64 B, size from next symbol */
static u_char _send_buffer[64];
/* .bss 20 B, size from next symbol */
static u_char _csdata[20];
/* .bss 4 B, size from next symbol */
static u_char sif0_handleid[4];
/* .bss 40 B, size from next symbol */
static u_char _data_table[40];
/* .bss 256 B, size from next symbol */
static u_char _sys_buffer[256];
/* .bss 128 B, size from next symbol */
static u_char soft_reg[128];
