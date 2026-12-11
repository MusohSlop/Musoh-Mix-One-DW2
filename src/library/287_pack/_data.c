/* Data of 287_pack.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _strmap[40];

/* .data 160 B */
static u_int _strmap[40] = {
    0x00000000, 0x000000e0, 0x00000000, 0x000000ff,
    0xffc00000, 0x000000bd, 0xffffffff, 0x000000ff,
    0xffa00000, 0x000000bd, 0xffffffff, 0x000000ff,
    0xffa10000, 0x000000bd, 0xffffffff, 0x000000ff,
    0xff900000, 0x000000bd, 0xffffffff, 0x000000ff,
    0x00000000, 0x000000c0, 0x00000000, 0x000000ff,
    0x80000000, 0x000000bd, 0xff000000, 0x000000ff,
    0xa0000000, 0x000000bd, 0xff000000, 0x000000ff,
    0x88000000, 0x000000bd, 0xff000000, 0x000000ff,
    0x90000000, 0x000000bd, 0xff000000, 0x000000ff
};
/* ES_DSM_trick_mode_add_copy_CRC.39 (.data, 16 B): function-local static, defined by its function source */
