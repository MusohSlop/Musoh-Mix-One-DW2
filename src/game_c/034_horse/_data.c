/* Data of 034_horse.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif


static u_int horse_model[8];
static u_int horse_tim[8];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gModelHorse[36] __attribute__((aligned(16)));
#else
extern u_int gModelHorse[16];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gHorseMotion[8] __attribute__((aligned(16)));
#else
extern u_int gHorseMotion[4];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: HORSE_MAX HorseInfo of 0x250 bytes (034_horse.h), exactly: the digest map (digest64.c) takes a pointer
   into the table in proportion to the 32-bit one (0x200 a horse) */
#if DW2_REGION >= DW2_REGION_US && DW2_REGION < DW2_REGION_EU
#define DW2_HORSE_WORDS (48 * 0x250 / 4)
#else
#define DW2_HORSE_WORDS (64 * 0x250 / 4)
#endif
extern u_int gHorseInfo[DW2_HORSE_WORDS] __attribute__((aligned(16)));
extern u_int gHorseInfoBack[DW2_HORSE_WORDS] __attribute__((aligned(16)));
#else
#if DW2_REGION >= DW2_REGION_EU
extern u_int gHorseInfo[8192];
extern u_int gHorseInfoBack[8192];
#elif DW2_REGION >= DW2_REGION_US
extern u_int gHorseInfo[6144];
extern u_int gHorseInfoBack[6144];
#else
extern u_int gHorseInfo[8192];
extern u_int gHorseInfoBack[8192];
#endif
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *gHorseInfoTop[1];
#else
extern u_int gHorseInfoTop[1];
#endif

/* .data 32 B */
static u_int horse_model[8] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00001d18, 0x00000045, 0x00000000, 0x00000000,
    0x00001d5d, 0x00000045
#else
    0x00001d43, 0x00000045, 0x00000000, 0x00000000,
    0x00001d88, 0x00000045
#endif
};
/* .data 32 B */
static u_int horse_tim[8] = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000579, 0x00000012, 0x00000000, 0x00000000,
    0x0000058b, 0x00000012
#else
    0x000005a4, 0x00000012, 0x00000000, 0x00000000,
    0x000005b6, 0x00000012
#endif
};
/* .data 64 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 96 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gModelHorse[36] __attribute__((aligned(16))) = {
    0
};
#else
u_int gModelHorse[16] = {
    0
};
#endif
/* .data 16 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 32 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gHorseMotion[8] __attribute__((aligned(16))) = {
    0
};
#else
u_int gHorseMotion[4] = {
    0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: the 64-bit HorseInfo tables (see above) */
u_int gHorseInfo[DW2_HORSE_WORDS] __attribute__((aligned(16))) = {
    0
};
u_int gHorseInfoBack[DW2_HORSE_WORDS] __attribute__((aligned(16))) = {
    0
};
#else
#if DW2_REGION >= DW2_REGION_EU
/* .data 32768 B */
u_int gHorseInfo[8192] = {
#elif DW2_REGION >= DW2_REGION_US
/* .data 24576 B */
u_int gHorseInfo[6144] = {
#else
/* .data 32768 B */
u_int gHorseInfo[8192] = {
#endif
    0
};
#if DW2_REGION >= DW2_REGION_EU
/* .data 32768 B */
u_int gHorseInfoBack[8192] = {
#elif DW2_REGION >= DW2_REGION_US
/* .data 24576 B */
u_int gHorseInfoBack[6144] = {
#else
/* .data 32768 B */
u_int gHorseInfoBack[8192] = {
#endif
    0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
void *gHorseInfoTop[1] = {
    gHorseInfo
};
#else
/* .sdata 4 B */
u_int gHorseInfoTop[1] = {
    (u_int)gHorseInfo
};
#endif
