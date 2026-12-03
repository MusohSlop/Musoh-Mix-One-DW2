/* Data of 164_effctlow.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int _bPCRTCBlur[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int _pgsDBuff[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char _pgsDBuff[4];
#endif
static u_char _uiFrameNum[4];
static u_char sSysDisp1[32];

/* .sdata 4 B */
static u_int _bPCRTCBlur[1] = {
    0
};
/* .sbss 4 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int _pgsDBuff[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char _pgsDBuff[4];
#endif
/* .sbss 4 B, size from next symbol */
static u_char _uiFrameNum[4];
/* .bss 32 B, size from next symbol */
static u_char sSysDisp1[32];
