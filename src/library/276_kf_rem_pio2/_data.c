/* Data of 276_kf_rem_pio2.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static const u_int init_jk[3];
static const u_int PIo2[11];
static const u_int zero[1];
static const u_int one[1];
static const u_int two8[1];
static const u_int twon8[1];

/* .rodata 12 B */
static const u_int init_jk[3] = {
    0x00000004, 0x00000007, 0x00000009
};
/* .rodata 44 B */
static const u_int PIo2[11] = {
    0x3fc90000, 0x39f00000, 0x37da0000, 0x33a20000,
    0x2e840000, 0x2b500000, 0x27c20000, 0x22d00000,
    0x1fc40000, 0x1bc60000, 0x17440000
};
/* .rodata 4 B */
static const u_int zero[1] = {
    0
};
/* .rodata 4 B */
static const u_int one[1] = {
    0x3f800000
};
/* .rodata 4 B */
static const u_int two8[1] = {
    0x43800000
};
/* .rodata 4 B */
static const u_int twon8[1] = {
    0x3b800000
};
