/* Data of 032_fobcon.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int fobjFile[32];
static u_int lineFile[32];
static u_int unitLineFile[32];
static u_int sebFile[32];
static u_int weatherFile[32];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int fieldObj[4096] __attribute__((aligned(16)));
#else
extern u_int fieldObj[2048];
#endif
extern u_int weather[64];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pLineListHead[2] __attribute__((aligned(16)));
#else
extern u_int pLineListHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pLineListTail[2] __attribute__((aligned(16)));
#else
extern u_int pLineListTail[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pULineListHead[2] __attribute__((aligned(16)));
#else
extern u_int pULineListHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pULineListTail[2] __attribute__((aligned(16)));
#else
extern u_int pULineListTail[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pAreaSeHead[2] __attribute__((aligned(16)));
#else
extern u_int pAreaSeHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pFobjHeapHead[2] __attribute__((aligned(16)));
#else
extern u_int pFobjHeapHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pFobjHeap[2] __attribute__((aligned(16)));
#else
extern u_int pFobjHeap[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pLineHeapHead[2] __attribute__((aligned(16)));
#else
extern u_int pLineHeapHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pLineHeap[2] __attribute__((aligned(16)));
#else
extern u_int pLineHeap[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pUlHeapHead[2] __attribute__((aligned(16)));
#else
extern u_int pUlHeapHead[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int pUlHeap[2] __attribute__((aligned(16)));
#else
extern u_int pUlHeap[1];
#endif
static u_char fieldHeaderNum[4];
static u_char blockHeaderNum[4];

/* .data 128 B */
static u_int fobjFile[32] = {
#if DW2_REGION >= DW2_REGION_EU
    0x000066d8, 0x0000016c, 0x00000000, 0x00000000,
    0x00004cc8, 0x000001b7, 0x00000000, 0x00000000,
    0x00008f55, 0x00000193, 0x00000000, 0x00000000,
    0x00009c90, 0x0000015f, 0x00000000, 0x00000000,
    0x00007fb7, 0x00000094, 0x00000000, 0x00000000,
    0x00005a38, 0x0000013b, 0x00000000, 0x00000000,
    0x0000a7be, 0x000001bf, 0x00000000, 0x00000000,
    0x00007369, 0x0000019b
#elif DW2_REGION >= DW2_REGION_US
    0x00006e79, 0x0000016c, 0x00000000, 0x00000000,
    0x00005469, 0x000001b7, 0x00000000, 0x00000000,
    0x000096f6, 0x00000193, 0x00000000, 0x00000000,
    0x0000a431, 0x0000015f, 0x00000000, 0x00000000,
    0x00008758, 0x00000094, 0x00000000, 0x00000000,
    0x000061d9, 0x0000013b, 0x00000000, 0x00000000,
    0x0000af5f, 0x000001bf, 0x00000000, 0x00000000,
    0x00007b0a, 0x0000019b
#else
    0x00006e7c, 0x0000016c, 0x00000000, 0x00000000,
    0x00005469, 0x000001b7, 0x00000000, 0x00000000,
    0x000096f4, 0x00000193, 0x00000000, 0x00000000,
    0x0000a42f, 0x0000015f, 0x00000000, 0x00000000,
    0x00008758, 0x00000094, 0x00000000, 0x00000000,
    0x000061da, 0x0000013b, 0x00000000, 0x00000000,
    0x0000af5d, 0x000001bf, 0x00000000, 0x00000000,
    0x00007b0b, 0x0000019b
#endif
};
/* .data 128 B */
static u_int lineFile[32] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00006844, 0x0000000b, 0x00000000, 0x00000000,
    0x00004e7f, 0x00000012, 0x00000000, 0x00000000,
    0x000090e8, 0x0000000e, 0x00000000, 0x00000000,
    0x00009def, 0x0000000c, 0x00000000, 0x00000000,
    0x0000804b, 0x00000013, 0x00000000, 0x00000000,
    0x00005b73, 0x0000000d, 0x00000000, 0x00000000,
    0x0000a97d, 0x0000000d, 0x00000000, 0x00000000,
    0x00007504, 0x00000012
#elif DW2_REGION >= DW2_REGION_US
    0x00006fe5, 0x0000000b, 0x00000000, 0x00000000,
    0x00005620, 0x00000012, 0x00000000, 0x00000000,
    0x00009889, 0x0000000e, 0x00000000, 0x00000000,
    0x0000a590, 0x0000000c, 0x00000000, 0x00000000,
    0x000087ec, 0x00000013, 0x00000000, 0x00000000,
    0x00006314, 0x0000000d, 0x00000000, 0x00000000,
    0x0000b11e, 0x0000000d, 0x00000000, 0x00000000,
    0x00007ca5, 0x00000012
#else
    0x00006fe8, 0x0000000b, 0x00000000, 0x00000000,
    0x00005620, 0x00000012, 0x00000000, 0x00000000,
    0x00009887, 0x0000000e, 0x00000000, 0x00000000,
    0x0000a58e, 0x0000000c, 0x00000000, 0x00000000,
    0x000087ec, 0x00000013, 0x00000000, 0x00000000,
    0x00006315, 0x0000000d, 0x00000000, 0x00000000,
    0x0000b11c, 0x0000000d, 0x00000000, 0x00000000,
    0x00007ca6, 0x00000012
#endif
};
/* .data 128 B */
static u_int unitLineFile[32] = {
#if DW2_REGION >= DW2_REGION_EU
    0x000068e4, 0x00000021, 0x00000000, 0x00000000,
    0x00004ed3, 0x0000001d, 0x00000000, 0x00000000,
    0x000091c9, 0x0000002a, 0x00000000, 0x00000000,
    0x00009e33, 0x00000013, 0x00000000, 0x00000000,
    0x000080bb, 0x00000027, 0x00000000, 0x00000000,
    0x00005c39, 0x00000027, 0x00000000, 0x00000000,
    0x0000aa0a, 0x00000021, 0x00000000, 0x00000000,
    0x0000759f, 0x00000022
#elif DW2_REGION >= DW2_REGION_US
    0x00007085, 0x00000021, 0x00000000, 0x00000000,
    0x00005674, 0x0000001d, 0x00000000, 0x00000000,
    0x0000996a, 0x0000002a, 0x00000000, 0x00000000,
    0x0000a5d4, 0x00000013, 0x00000000, 0x00000000,
    0x0000885c, 0x00000027, 0x00000000, 0x00000000,
    0x000063da, 0x00000027, 0x00000000, 0x00000000,
    0x0000b1ab, 0x00000021, 0x00000000, 0x00000000,
    0x00007d40, 0x00000022
#else
    0x00007087, 0x00000021, 0x00000000, 0x00000000,
    0x00005674, 0x0000001d, 0x00000000, 0x00000000,
    0x00009968, 0x0000002a, 0x00000000, 0x00000000,
    0x0000a5d2, 0x00000013, 0x00000000, 0x00000000,
    0x0000885b, 0x00000027, 0x00000000, 0x00000000,
    0x000063dd, 0x00000027, 0x00000000, 0x00000000,
    0x0000b1a8, 0x00000021, 0x00000000, 0x00000000,
    0x00007d41, 0x00000022
#endif
};
/* .data 128 B */
static u_int sebFile[32] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00006970, 0x00000004, 0x00000000, 0x00000000,
    0x00004f79, 0x00000004, 0x00000000, 0x00000000,
    0x0000924f, 0x00000004, 0x00000000, 0x00000000,
    0x00009ea2, 0x00000004, 0x00000000, 0x00000000,
    0x00008154, 0x00000004, 0x00000000, 0x00000000,
    0x00005cc8, 0x00000004, 0x00000000, 0x00000000,
    0x0000aa9d, 0x00000004, 0x00000000, 0x00000000,
    0x0000760f, 0x00000004
#elif DW2_REGION >= DW2_REGION_US
    0x00007111, 0x00000004, 0x00000000, 0x00000000,
    0x0000571a, 0x00000004, 0x00000000, 0x00000000,
    0x000099f0, 0x00000004, 0x00000000, 0x00000000,
    0x0000a643, 0x00000004, 0x00000000, 0x00000000,
    0x000088f5, 0x00000004, 0x00000000, 0x00000000,
    0x00006469, 0x00000004, 0x00000000, 0x00000000,
    0x0000b23e, 0x00000004, 0x00000000, 0x00000000,
    0x00007db0, 0x00000004
#else
    0x00007113, 0x00000004, 0x00000000, 0x00000000,
    0x0000571a, 0x00000004, 0x00000000, 0x00000000,
    0x000099ee, 0x00000004, 0x00000000, 0x00000000,
    0x0000a641, 0x00000004, 0x00000000, 0x00000000,
    0x000088f4, 0x00000004, 0x00000000, 0x00000000,
    0x0000646c, 0x00000004, 0x00000000, 0x00000000,
    0x0000b23b, 0x00000004, 0x00000000, 0x00000000,
    0x00007db1, 0x00000004
#endif
};
/* .data 128 B */
static u_int weatherFile[32] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00006974, 0x00000001, 0x00000000, 0x00000000,
    0x00004f7d, 0x00000001, 0x00000000, 0x00000000,
    0x00009253, 0x00000001, 0x00000000, 0x00000000,
    0x00009ea6, 0x00000001, 0x00000000, 0x00000000,
    0x00008158, 0x00000001, 0x00000000, 0x00000000,
    0x00005ccc, 0x00000001, 0x00000000, 0x00000000,
    0x0000aaa1, 0x00000001, 0x00000000, 0x00000000,
    0x00007613, 0x00000001
#elif DW2_REGION >= DW2_REGION_US
    0x00007115, 0x00000001, 0x00000000, 0x00000000,
    0x0000571e, 0x00000001, 0x00000000, 0x00000000,
    0x000099f4, 0x00000001, 0x00000000, 0x00000000,
    0x0000a647, 0x00000001, 0x00000000, 0x00000000,
    0x000088f9, 0x00000001, 0x00000000, 0x00000000,
    0x0000646d, 0x00000001, 0x00000000, 0x00000000,
    0x0000b242, 0x00000001, 0x00000000, 0x00000000,
    0x00007db4, 0x00000001
#else
    0x00007117, 0x00000001, 0x00000000, 0x00000000,
    0x0000571e, 0x00000001, 0x00000000, 0x00000000,
    0x000099f2, 0x00000001, 0x00000000, 0x00000000,
    0x0000a645, 0x00000001, 0x00000000, 0x00000000,
    0x000088f8, 0x00000001, 0x00000000, 0x00000000,
    0x00006470, 0x00000001, 0x00000000, 0x00000000,
    0x0000b23f, 0x00000001, 0x00000000, 0x00000000,
    0x00007db5, 0x00000001
#endif
};
/* .data 8192 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 16384 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int fieldObj[4096] __attribute__((aligned(16))) = {
    0
};
#else
u_int fieldObj[2048] = {
    0
};
#endif
/* .data 256 B */
u_int weather[64] = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pLineListHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pLineListHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pLineListTail[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pLineListTail[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pULineListHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pULineListHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pULineListTail[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pULineListTail[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pAreaSeHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pAreaSeHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pFobjHeapHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pFobjHeapHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pFobjHeap[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pFobjHeap[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pLineHeapHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pLineHeapHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pLineHeap[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pLineHeap[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pUlHeapHead[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pUlHeapHead[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int pUlHeap[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int pUlHeap[1] = {
    0
};
#endif
/* .sbss 4 B, size from next symbol */
static u_char fieldHeaderNum[4];
/* .sbss 4 B, size from next symbol */
static u_char blockHeaderNum[4];
