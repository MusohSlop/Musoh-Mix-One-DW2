/* Data of 049_item.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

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
static u_int gItemData[75];
#else
static u_int gItemData[72];
#endif
static u_int pgItemModelData[1];
#if DW2_REGION == DW2_REGION_FR
static u_char gItemBuf[63520];
#else
static u_char gItemBuf[63536];
#endif

/* .data 12 B */
static u_int gItemResultTime[3] = {
#if DW2_REGION >= DW2_REGION_EU
    0x000005dc, 0x000005dc, 0x000001f4
#else
    0x00000708, 0x00000708, 0x00000258
#endif
};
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
/* .sdata 4 B */
static u_int pgItemModelData[1] = {
    0
};
#if DW2_REGION == DW2_REGION_FR
/* .bss 63520 B, size from next symbol */
static u_char gItemBuf[63520];
#else
/* .bss 63536 B, size from next symbol */
static u_char gItemBuf[63536];
#endif
