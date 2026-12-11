/* Data of 260_sf_atan.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static const u_int atanhi[4];
static const u_int atanlo[4];
static const u_int aT[11];
static const u_int one[1];
static const u_int huge[1];

/* .rodata 16 B */
static const u_int atanhi[4] = {
    0x3eed6338, 0x3f490fda, 0x3f7b985e, 0x3fc90fda
};
/* .rodata 16 B */
static const u_int atanlo[4] = {
    0x31ac3769, 0x33222168, 0x33140fb4, 0x33a22168
};
/* .rodata 44 B */
static const u_int aT[11] = {
    0x3eaaaaab, 0xbe4ccccd, 0x3e124925, 0xbde38e38,
    0x3dba2e6e, 0xbd9d8795, 0x3d886b35, 0xbd6ef16b,
    0x3d4bda59, 0xbd15a221, 0x3c8569d7
};
/* .rodata 4 B */
static const u_int one[1] = {
    0x3f800000
};
/* .rodata 4 B */
static const u_int huge[1] = {
    0x7149f2ca
};
