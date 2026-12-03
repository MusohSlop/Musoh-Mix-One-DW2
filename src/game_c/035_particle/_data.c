/* Data of 035_particle.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int PARTENVSET_TAG[4];
static u_int sym_upVector_201[4] __asm__("upVector.201");
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int part_convP[40] __attribute__((aligned(16)));   /* x86-64: declared up to 160 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char part_convP[80];
#endif

/* .data 16 B */
u_int PARTENVSET_TAG[4] = {
    0x00008009, 0x10000000, 0x0000000e
};
/* .data 16 B */
static u_int sym_upVector_201[4] __asm__("upVector.201") = {
    0x00000000, 0xbf800000, 0x00000000, 0x3f800000
};
/* .bss 80 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int part_convP[40] __attribute__((aligned(16)));   /* x86-64: declared up to 160 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char part_convP[80];
#endif
