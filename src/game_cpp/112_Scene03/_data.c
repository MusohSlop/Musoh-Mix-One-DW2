/* Data of 112_Scene03.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the saved CModelData pointer (CScene03::Update's savedModel) is 8 bytes on x86-64 */
#if DW2_REGION >= DW2_REGION_US
static u_int sym_pModelData_1632[2] __asm__("pModelData.1632") __attribute__((aligned(8)));
#else
static u_int sym_pModelData_1635[2] __asm__("pModelData.1635") __attribute__((aligned(8)));
#endif
#else
#if DW2_REGION >= DW2_REGION_US
static u_int sym_pModelData_1632[1] __asm__("pModelData.1632");
#else
static u_int sym_pModelData_1635[1] __asm__("pModelData.1635");
#endif
#endif

/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
#if DW2_REGION >= DW2_REGION_US
static u_int sym_pModelData_1632[2] __asm__("pModelData.1632") __attribute__((aligned(8))) = {
#else
static u_int sym_pModelData_1635[2] __asm__("pModelData.1635") __attribute__((aligned(8))) = {
#endif
    0, 0
};
#else
#if DW2_REGION >= DW2_REGION_US
static u_int sym_pModelData_1632[1] __asm__("pModelData.1632") = {
#else
static u_int sym_pModelData_1635[1] __asm__("pModelData.1635") = {
#endif
    0
};
#endif
#if DW2_REGION == DW2_REGION_FR
/* 0x3e7ae8 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7ae8[1] = { 0x7f808080 };
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e7908 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e7908[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e6350 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e6350[1] = { 0x7f808080 };
#elif DW2_REGION >= DW2_REGION_US
/* 0x3e2990 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3e2990[1] = { 0x7f808080 };
#else
/* 0x3bc8d0 .sdata 4 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
u_int anon_3bc8d0[1] = { 0x7f808080 };
#endif
