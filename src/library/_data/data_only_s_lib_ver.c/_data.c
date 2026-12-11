/* Data of data-only s_lib_ver.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern const u_int __fdlib_version[];

/* .rodata 4 B */
const u_int __fdlib_version[] = {
    0x00000001
};
