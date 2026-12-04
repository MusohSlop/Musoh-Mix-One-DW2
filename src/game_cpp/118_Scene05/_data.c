/* Data of 118_Scene05.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _nWeaponHitFrame[6];
static u_char _nHitCnt[4];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): six CModelData pointers (Init__8CScene05 stores them, Finish reads them): 48 bytes on x86-64 */
static u_char pModelData[48] __attribute__((aligned(16)));
#else
static u_char pModelData[32];
#endif

/* .data 24 B */
static u_int _nWeaponHitFrame[6] = {
    0x00000048, 0x00000064, 0x00000068, 0x0000006d,
    0x00000071, 0x00000086
};
/* .sbss 4 B, size from next symbol */
static u_char _nHitCnt[4];
/* .bss 32 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_char pModelData[48] __attribute__((aligned(16)));
#else
static u_char pModelData[32];
#endif
