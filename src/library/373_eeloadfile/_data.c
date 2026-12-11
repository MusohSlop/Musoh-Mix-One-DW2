/* Data of 373_eeloadfile.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _bind_check[1];
static u_char _senddata[512];
static u_char cd[64];

/* .data 4 B */
static u_int _bind_check[1] = {
    0xffffffff
};
/* .bss 512 B, size from next symbol */
static u_char _senddata[512];
/* .bss 64 B, size from next symbol */
static u_char cd[64];
