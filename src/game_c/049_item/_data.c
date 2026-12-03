/* Data of 049_item.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct dw2_row_gItemData { u_int w0; u_int w1; void *w2; };
#endif

extern u_char ItemResultATK_UP[];
extern u_char ItemResultDEF_UP[];
extern u_char ItemResultGET_ARROW[];
extern u_char ItemResultHP_UP[];
extern u_char ItemResultKADA[];
extern u_char ItemResultMAX_UP[];
extern u_char ItemResultSERVICE_UP[];
extern u_char ItemResultSET_STATUS[];
extern u_char ItemResultSP_UP[];
#if DW2_REGION >= DW2_REGION_US
extern u_char ItemResultSaveGame[];
#endif

static u_int gItemResultTime[3];
#if DW2_REGION >= DW2_REGION_US
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static struct dw2_row_gItemData gItemData[25];
#else
static u_int gItemData[75];
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static struct dw2_row_gItemData gItemData[24];
#else
static u_int gItemData[72];
#endif
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int pgItemModelData[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_int pgItemModelData[1];
#endif
#if DW2_REGION == DW2_REGION_FR
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static u_char gItemBuf[__SIZEOF_POINTER__ == 8 ? 64512 : 63520];   /* x86-64: 64 items of 0x3f0 bytes (049_item.h ItemBuf) */
#else
static u_char gItemBuf[63520];
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static u_char gItemBuf[__SIZEOF_POINTER__ == 8 ? 64512 : 63536];   /* x86-64: 64 items of 0x3f0 bytes (049_item.h ItemBuf) */
#else
static u_char gItemBuf[63536];
#endif
#endif

/* .data 12 B */
static u_int gItemResultTime[3] = {
#if DW2_PAL
    0x000005dc, 0x000005dc, 0x000001f4
#else
    0x00000708, 0x00000708, 0x00000258
#endif
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION >= DW2_REGION_US
/* .data 300 B */
static struct dw2_row_gItemData gItemData[25] = {
#else
/* .data 288 B */
static struct dw2_row_gItemData gItemData[24] = {
#endif
    0x00000000, 0x00000032, ItemResultHP_UP, 0x00000001,
    0x00000064, ItemResultHP_UP, 0x00000002, 0x000000c8,
    ItemResultHP_UP, 0x00000003, 0x00000190, ItemResultHP_UP,
    0x00000004, 0x00000005, ItemResultGET_ARROW, 0x00000005,
    0x0000000a, ItemResultGET_ARROW, 0x00000006, 0x0000000f,
    ItemResultGET_ARROW, 0x00000007, 0x00000014, ItemResultGET_ARROW,
    0x00000008, 0x00000001, ItemResultATK_UP, 0x00000009,
    0x00000002, ItemResultATK_UP, 0x0000000a, 0x00000004,
    ItemResultATK_UP, 0x0000000b, 0x00000008, ItemResultATK_UP,
    0x0000000c, 0x00000001, ItemResultDEF_UP, 0x0000000d,
    0x00000002, ItemResultDEF_UP, 0x0000000e, 0x00000004,
    ItemResultDEF_UP, 0x0000000f, 0x00000008, ItemResultDEF_UP,
    0x00000010, 0x0000000a, ItemResultMAX_UP, 0x00000011,
    0x00000190, ItemResultSP_UP, 0x00000012, 0x00000000,
    ItemResultKADA, 0x00000013, 0x00000000, ItemResultSET_STATUS,
    0x00000014, 0x00000001, ItemResultSET_STATUS, 0x00000015,
    0x00000002, ItemResultSET_STATUS, 0x00000016, 0x0000000a,
#if DW2_REGION >= DW2_REGION_US
    ItemResultATK_UP, 0x00000017, 0x000007d0, ItemResultSERVICE_UP,
    0x00000018, 0x00000000, ItemResultSaveGame
#else
    ItemResultATK_UP, 0x00000017, 0x000007d0, ItemResultSERVICE_UP
#endif
};
#else
#if DW2_REGION >= DW2_REGION_US
/* .data 300 B */
static u_int gItemData[75] = {
#else
/* .data 288 B */
static u_int gItemData[72] = {
#endif
    0x00000000, 0x00000032, (u_int)ItemResultHP_UP, 0x00000001,
    0x00000064, (u_int)ItemResultHP_UP, 0x00000002, 0x000000c8,
    (u_int)ItemResultHP_UP, 0x00000003, 0x00000190, (u_int)ItemResultHP_UP,
    0x00000004, 0x00000005, (u_int)ItemResultGET_ARROW, 0x00000005,
    0x0000000a, (u_int)ItemResultGET_ARROW, 0x00000006, 0x0000000f,
    (u_int)ItemResultGET_ARROW, 0x00000007, 0x00000014, (u_int)ItemResultGET_ARROW,
    0x00000008, 0x00000001, (u_int)ItemResultATK_UP, 0x00000009,
    0x00000002, (u_int)ItemResultATK_UP, 0x0000000a, 0x00000004,
    (u_int)ItemResultATK_UP, 0x0000000b, 0x00000008, (u_int)ItemResultATK_UP,
    0x0000000c, 0x00000001, (u_int)ItemResultDEF_UP, 0x0000000d,
    0x00000002, (u_int)ItemResultDEF_UP, 0x0000000e, 0x00000004,
    (u_int)ItemResultDEF_UP, 0x0000000f, 0x00000008, (u_int)ItemResultDEF_UP,
    0x00000010, 0x0000000a, (u_int)ItemResultMAX_UP, 0x00000011,
    0x00000190, (u_int)ItemResultSP_UP, 0x00000012, 0x00000000,
    (u_int)ItemResultKADA, 0x00000013, 0x00000000, (u_int)ItemResultSET_STATUS,
    0x00000014, 0x00000001, (u_int)ItemResultSET_STATUS, 0x00000015,
    0x00000002, (u_int)ItemResultSET_STATUS, 0x00000016, 0x0000000a,
#if DW2_REGION >= DW2_REGION_US
    (u_int)ItemResultATK_UP, 0x00000017, 0x000007d0, (u_int)ItemResultSERVICE_UP,
    0x00000018, 0x00000000, (u_int)ItemResultSaveGame
#else
    (u_int)ItemResultATK_UP, 0x00000017, 0x000007d0, (u_int)ItemResultSERVICE_UP
#endif
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
static u_int pgItemModelData[2] __attribute__((aligned(16))) = {
    0
};
#else
static u_int pgItemModelData[1] = {
    0
};
#endif
#if DW2_REGION == DW2_REGION_FR
/* .bss 63520 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static u_char gItemBuf[__SIZEOF_POINTER__ == 8 ? 64512 : 63520];   /* x86-64: 64 items of 0x3f0 bytes (049_item.h ItemBuf) */
#else
static u_char gItemBuf[63520];
#endif
#else
/* .bss 63536 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static u_char gItemBuf[__SIZEOF_POINTER__ == 8 ? 64512 : 63536];   /* x86-64: 64 items of 0x3f0 bytes (049_item.h ItemBuf) */
#else
static u_char gItemBuf[63536];
#endif
#endif
