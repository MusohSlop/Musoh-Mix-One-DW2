/* Data of 006_cdlib.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif


static u_int gDataSector[2];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
static char *gDataFileName[2];
#else
static u_int gDataFileName[2];
#endif
extern u_int gSecReadListCnt[1];
extern u_int gSecReadListNow[1];
extern u_int gLockTime[1];
static u_int gCdRMode[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int gSecReadList[2052] __attribute__((aligned(16)));   /* x86-64: declared up to 6144 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char gSecReadList[4096];
#endif

/* .sdata 8 B */
static u_int gDataSector[2] = {
    0
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 8 B */
static char *gDataFileName[2] = {
    "\\LINKDATA.BNS;1", "\\BGM.BNS;1"
};
#else
/* .sdata 8 B */
static u_int gDataFileName[2] = {
    (u_int)"\\LINKDATA.BNS;1", (u_int)"\\BGM.BNS;1"
};
#endif
/* .sdata 4 B */
u_int gSecReadListCnt[1] = {
    0
};
/* .sdata 4 B */
u_int gSecReadListNow[1] = {
    0
};
/* .sdata 4 B */
u_int gLockTime[1] = {
    0
};
/* .sdata 4 B */
static u_int gCdRMode[1] = {
    0x0000010a
};
/* .bss 4096 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int gSecReadList[2052] __attribute__((aligned(16)));   /* x86-64: declared up to 6144 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char gSecReadList[4096];
#endif
