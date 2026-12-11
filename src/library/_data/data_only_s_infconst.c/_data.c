/* Data of data-only s_infconst.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern const u_int __infinity[];

/* .rodata 8 B */
const u_int __infinity[] = {
    0x00000000, 0x7ff00000
};
