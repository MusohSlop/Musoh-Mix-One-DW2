/* Data of 021_frame.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int gShootPosition[8];

/* .data 32 B */
u_int gShootPosition[8] = {
    0x00000000, 0xc3020000, 0x43340000, 0x3f800000,
    0xc0c00000, 0xc3080000, 0x43340000, 0x3f800000
};
