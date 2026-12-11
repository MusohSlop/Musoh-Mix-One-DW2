/* Data of 278_kf_tan.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static const u_int one[1];
static const u_int pio4[1];
static const u_int pio4lo[1];
static const u_int T[13];

/* .rodata 4 B */
static const u_int one[1] = {
    0x3f800000
};
/* .rodata 4 B */
static const u_int pio4[1] = {
    0x3f490fda
};
/* .rodata 4 B */
static const u_int pio4lo[1] = {
    0x33222168
};
/* .rodata 52 B */
static const u_int T[13] = {
    0x3eaaaaab, 0x3e088889, 0x3d5d0dd1, 0x3cb327a4,
    0x3c11371f, 0x3b6b6916, 0x3abede48, 0x3a1a26c8,
    0x398137b9, 0x38a3f445, 0x3895c07a, 0xb79bae5f,
    0x37d95384
};
