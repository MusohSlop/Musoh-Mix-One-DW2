/* Data of 062_evefctt.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _arnForcePos[40];
static u_int _bUnlinkPillar[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int _pfPos[4] __attribute__((aligned(16)));   /* x86-64: declared up to 16 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char _pfPos[8];
#endif

/* .data 160 B */
static u_int _arnForcePos[40] = {
    0xfffff298, 0xffffefdd, 0xfffff2ac, 0xfffff815,
    0xfffff287, 0x00000098, 0xfffff286, 0x000009e6,
    0xffffee4d, 0xfffff31e, 0xffffee2c, 0xfffffc6c,
    0xffffee48, 0x000004bf, 0xffffe9cc, 0xfffff306,
    0xffffe9de, 0xfffffc7d, 0xffffe9db, 0x000004d0,
    0xffffe583, 0xfffff309, 0xffffe588, 0xfffffc4e,
    0xffffe579, 0x000004bd, 0xffffe113, 0xfffff32e,
    0xffffe134, 0xfffffc50, 0xffffe112, 0x000004b3,
    0xffffdcc0, 0xffffefe0, 0xffffdcc1, 0xfffff81c,
    0xffffdcc5, 0x0000006d, 0xffffdcaf, 0x000009e4
};
/* .sdata 4 B */
static u_int _bUnlinkPillar[1] = {
    0
};
/* .sbss 8 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int _pfPos[4] __attribute__((aligned(16)));   /* x86-64: declared up to 16 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char _pfPos[8];
#endif
