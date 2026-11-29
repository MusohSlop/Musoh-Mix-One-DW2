/* Data of 019_stage2.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int sym_water_env_198[72] __asm__("water_env.198");
extern u_int Stage_anim_flag[1];

/* .data 288 B */
static u_int sym_water_env_198[72] __asm__("water_env.198") = {
    0x3b03126f, 0xba83126f, 0x43000000, 0x00000000,
    0xba83126f, 0x42800000, 0x3a83126f, 0x3b03126f,
    0x42800000, 0x3b03126f, 0x00000000, 0x43000000,
    0x3a83126f, 0xba83126f, 0x42000000, 0x3b83126f,
    0x00000000, 0x42000000, 0x00000000, 0x3b03126f,
    0x43000000, 0x00000000, 0x3c03126f, 0x42200000,
    0x3a83126f, 0x3b83126f, 0x42200000, 0x3a83126f,
    0x3a83126f, 0x43000000, 0x00000000, 0x3b83126f,
    0x42800000, 0x3a83126f, 0x3b03126f, 0x42800000,
    0x00000000, 0x00000000, 0x43000000, 0xba83126f,
    0x3b83126f, 0x42200000, 0xbb03126f, 0x3b449ba6,
    0x42200000, 0x00000000, 0x3b83126f, 0x43000000,
    0x3a83126f, 0x3b83126f, 0x42200000, 0x3a83126f,
    0x3b83126f, 0x42200000, 0x00000000, 0x00000000,
    0x43000000, 0xba83126f, 0x3b83126f, 0x42200000,
    0xbb03126f, 0x3b449ba6, 0x42200000, 0xbb449ba6,
    0xba83126f, 0x43000000, 0x00000000, 0x3ba3d70a,
    0x42200000, 0xba83126f, 0x3b449ba6, 0x42200000
};
/* .sdata 4 B */
u_int Stage_anim_flag[1] = {
    0
};
