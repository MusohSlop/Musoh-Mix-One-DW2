/* Data of 040_cobcon.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int cobjFile[32];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pCobjHeapHead[2] __attribute__((aligned(16)));
#else
extern u_int pCobjHeapHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pCobjHeap[2] __attribute__((aligned(16)));
#else
extern u_int pCobjHeap[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pCobjHead[2] __attribute__((aligned(16)));
#else
extern u_int pCobjHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pCobjTail[2] __attribute__((aligned(16)));
#else
extern u_int pCobjTail[1];
#endif

/* .data 128 B */
static u_int cobjFile[32] = {
#if DW2_REGION >= DW2_REGION_EU
    0x0000684f, 0x00000095, 0x00000000, 0x00000000,
    0x00004e91, 0x00000042, 0x00000000, 0x00000000,
    0x000090f6, 0x000000d3, 0x00000000, 0x00000000,
    0x00009dfb, 0x00000038, 0x00000000, 0x00000000,
    0x0000805e, 0x0000005d, 0x00000000, 0x00000000,
    0x00005b80, 0x000000b9, 0x00000000, 0x00000000,
    0x0000a98a, 0x00000080, 0x00000000, 0x00000000,
    0x00007516, 0x00000089
#elif DW2_REGION >= DW2_REGION_US
    0x00006ff0, 0x00000095, 0x00000000, 0x00000000,
    0x00005632, 0x00000042, 0x00000000, 0x00000000,
    0x00009897, 0x000000d3, 0x00000000, 0x00000000,
    0x0000a59c, 0x00000038, 0x00000000, 0x00000000,
    0x000087ff, 0x0000005d, 0x00000000, 0x00000000,
    0x00006321, 0x000000b9, 0x00000000, 0x00000000,
    0x0000b12b, 0x00000080, 0x00000000, 0x00000000,
    0x00007cb7, 0x00000089
#else
    0x00006ff3, 0x00000094, 0x00000000, 0x00000000,
    0x00005632, 0x00000042, 0x00000000, 0x00000000,
    0x00009895, 0x000000d3, 0x00000000, 0x00000000,
    0x0000a59a, 0x00000038, 0x00000000, 0x00000000,
    0x000087ff, 0x0000005c, 0x00000000, 0x00000000,
    0x00006322, 0x000000bb, 0x00000000, 0x00000000,
    0x0000b129, 0x0000007f, 0x00000000, 0x00000000,
    0x00007cb8, 0x00000089
#endif
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pCobjHeapHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pCobjHeapHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pCobjHeap[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pCobjHeap[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pCobjHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pCobjHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pCobjTail[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pCobjTail[1] = {
    0
};
#endif
