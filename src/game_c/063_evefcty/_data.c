/* Data of 063_evefcty.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int _psSheetObj[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char _psSheetObj[4];
#endif
static u_char _byStgEfctSEID[1];
static u_char _byStgEfctWindMode[1];
static u_char _byStgEfctFireMode[2];
static u_char _isEventDynamic[4];
static u_char _arsStgEfctFog[160];
static u_char _arsStgEfctBuff[65696];
static u_char _sThunderAlpha[96];
static u_char _arvObjOldDir[512];
static u_char _arvObjNowDir[512];
static u_char _arvObjPos[16384];
static u_char _unDispFlag[256];
static u_char _sThunderInfo[528];

/* .sbss 4 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int _psSheetObj[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char _psSheetObj[4];
#endif
/* .sbss 1 B, size from next symbol */
static u_char _byStgEfctSEID[1];
/* .sbss 1 B, size from next symbol */
static u_char _byStgEfctWindMode[1];
/* .sbss 2 B, size from next symbol */
static u_char _byStgEfctFireMode[2];
/* .sbss 4 B, size from next symbol */
static u_char _isEventDynamic[4];
/* .bss 160 B, size from next symbol */
static u_char _arsStgEfctFog[160];
/* .bss 65696 B, size from next symbol */
static u_char _arsStgEfctBuff[65696];
/* .bss 96 B, size from next symbol */
static u_char _sThunderAlpha[96];
/* .bss 512 B, size from next symbol */
static u_char _arvObjOldDir[512];
/* .bss 512 B, size from next symbol */
static u_char _arvObjNowDir[512];
/* .bss 16384 B, size from next symbol */
static u_char _arvObjPos[16384];
/* .bss 256 B, size from next symbol */
static u_char _unDispFlag[256];
/* .bss 528 B, size from next symbol */
static u_char _sThunderInfo[528];
