/* Data of 271_ef_fmod.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static const u_int one[1];
static const u_int Zero[2];

/* .rodata 4 B */
static const u_int one[1] = {
    0x3f800000
};
/* .rodata 8 B */
static const u_int Zero[2] = {
    0x00000000, 0x80000000
};
