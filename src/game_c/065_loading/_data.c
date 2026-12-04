/* Data of 065_loading.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


#if DW2_REGION >= DW2_REGION_EU
#else
static u_int sym_wwx_189[10] __asm__("wwx.189");
static u_int sym_posx_190[10] __asm__("posx.190");
static u_int sym_posy_191[10] __asm__("posy.191");
static u_int sym_size_192[10] __asm__("size.192");
static u_int sym_fcol_193[10] __asm__("fcol.193");
#endif
static u_int gNLcnt[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int NowLoadDispFunc[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char NowLoadDispFunc[4];
#endif

#if DW2_REGION >= DW2_REGION_EU
#else
/* .data 40 B */
static u_int sym_wwx_189[10] __asm__("wwx.189") = {
    0x000000c0, 0x00000060, 0x00000040, 0x00000060,
    0x000000a0, 0x00000080, 0x000000a0, 0x00000080,
    0x00000280, 0x000000dc
};
/* .data 40 B */
static u_int sym_posx_190[10] __asm__("posx.190") = {
    0x00000010, 0x000000c0, 0x00000120, 0x00000160,
    0x00000050, 0x00000060, 0x00000190, 0x000001a0,
    0x00000000, 0x00000190
};
/* .data 40 B */
static u_int sym_posy_191[10] __asm__("posy.191") = {
    0x00000010, 0x00000040, 0x00000040, 0x00000040,
    0x000000b0, 0x000000f0, 0x000000b0, 0x000000f0,
    0x00000080, 0x00000190
};
/* .data 40 B */
static u_int sym_size_192[10] __asm__("size.192") = {
    0x00000020, 0x00000020, 0x00000020, 0x00000020,
    0x00000020, 0x00000040, 0x00000020, 0x00000040,
    0x00000020, 0x00000014
};
/* .data 40 B */
static u_int sym_fcol_193[10] __asm__("fcol.193") = {
    0x0000000f, 0x00000002, 0x0000000f, 0x00000001,
    0x00000002, 0x00000002, 0x00000001, 0x00000001,
    0x00000006, 0x00000002
};
#endif
/* .sdata 4 B */
static u_int gNLcnt[1] = {
    0
};
/* .sbss 4 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int NowLoadDispFunc[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char NowLoadDispFunc[4];
#endif
