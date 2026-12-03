/* Data of 005_texture.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int game_gulTexData[400];
extern u_int csel_gulTexData[360];
extern u_int ending_gulTexData[24];
#if DW2_REGION >= DW2_REGION_EU
extern u_int main_gulClutData[4864];
#else
extern u_int main_gulClutData[5760];
#endif
extern u_int ending_gulClutData[2368];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gulTexData[2] __attribute__((aligned(16)));
#else
extern u_int gulTexData[1];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int gulClutData[2] __attribute__((aligned(16)));
#else
extern u_int gulClutData[1];
#endif
static u_char tex_buff_num[8];
static u_char clut_buff_num[4];
static u_char LoadImageEnv[96];

/* .data 1600 B */
u_int game_gulTexData[400] = {
    0
};
/* .data 1440 B */
u_int csel_gulTexData[360] = {
    0
};
/* .data 96 B */
u_int ending_gulTexData[24] = {
    0
};
#if DW2_REGION >= DW2_REGION_EU
/* .data 19456 B */
u_int main_gulClutData[4864] = {
#else
/* .data 23040 B */
u_int main_gulClutData[5760] = {
#endif
    0
};
/* .data 9472 B */
u_int ending_gulClutData[2368] = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gulTexData[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int gulTexData[1] = {
    0
};
#endif
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int gulClutData[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int gulClutData[1] = {
    0
};
#endif
/* .sbss 8 B, size from next symbol */
static u_char tex_buff_num[8];
/* .sbss 4 B, size from next symbol */
static u_char clut_buff_num[4];
/* .bss 96 B, size from next symbol */
static u_char LoadImageEnv[96];
