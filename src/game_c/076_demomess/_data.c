/* Data of 076_demomess.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


#if DW2_REGION == DW2_REGION_FR
static u_int DMesCharaData[15];
static u_int DMesXYPos[30];
#elif DW2_REGION == DW2_REGION_DE
static u_int DMesCharaData[12];
static u_int DMesXYPos[24];
#else
static u_int DMesCharaData[9];
static u_int DMesXYPos[18];
#endif
static u_char DMesTimer[4];
#if DW2_REGION == DW2_REGION_FR
static u_char DMesPktFont[6272];
#elif DW2_REGION == DW2_REGION_DE
static u_char DMesPktFont[5024];
#else
static u_char DMesPktFont[3776];
#endif

#if DW2_REGION == DW2_REGION_FR
/* .data 60 B */
static u_int DMesCharaData[15] = {
    0x0000000b, 0x0000001a, 0x0000001a, 0x0000001f,
    0x00000023, 0x0000000f, 0x0000001c, 0x0000001d,
    0x0000001f, 0x0000001c, 0x0000001d, 0x0000001e,
    0x0000000b, 0x0000001c, 0x0000001e
#elif DW2_REGION == DW2_REGION_DE
/* .data 48 B */
static u_int DMesCharaData[12] = {
    0x0000001d, 0x0000001e, 0x0000000b, 0x0000001c,
    0x0000001e, 0x0000000e, 0x0000001c, 0x0000002a,
    0x0000000d, 0x00000015, 0x0000000f, 0x00000018
#else
/* .data 36 B */
static u_int DMesCharaData[9] = {
    0x0000001a, 0x0000001f, 0x0000001d, 0x00000012,
    0x0000001d, 0x0000001e, 0x0000000b, 0x0000001c,
    0x0000001e
#endif
};
#if DW2_REGION == DW2_REGION_FR
/* .data 120 B */
static u_int DMesXYPos[30] = {
    0x000000b8, 0x00000114, 0x000000c8, 0x00000114,
    0x000000d8, 0x00000114, 0x000000e8, 0x00000114,
    0x000000f8, 0x00000114, 0x00000108, 0x00000114,
    0x00000118, 0x00000114, 0x00000138, 0x00000114,
    0x00000148, 0x00000114, 0x00000158, 0x00000114,
    0x00000178, 0x00000114, 0x00000188, 0x00000114,
    0x00000198, 0x00000114, 0x000001a8, 0x00000114,
    0x000001b8, 0x00000114
#elif DW2_REGION == DW2_REGION_DE
/* .data 96 B */
static u_int DMesXYPos[24] = {
    0x000000be, 0x00000114, 0x000000d2, 0x00000114,
    0x000000e6, 0x00000114, 0x000000fa, 0x00000114,
    0x0000010e, 0x00000114, 0x00000136, 0x00000114,
    0x0000014a, 0x00000114, 0x0000015e, 0x00000114,
    0x00000172, 0x00000114, 0x00000186, 0x00000114,
    0x0000019a, 0x00000114, 0x000001ae, 0x00000114
#elif DW2_REGION >= DW2_REGION_EU
/* .data 72 B */
static u_int DMesXYPos[18] = {
    0x000000c8, 0x00000114, 0x000000e0, 0x00000114,
    0x000000f8, 0x00000114, 0x00000110, 0x00000114,
    0x00000140, 0x00000114, 0x00000158, 0x00000114,
    0x00000170, 0x00000114, 0x00000188, 0x00000114,
    0x000001a0, 0x00000114
#else
/* .data 72 B */
static u_int DMesXYPos[18] = {
    0x000000c8, 0x000000ec, 0x000000e0, 0x000000ec,
    0x000000f8, 0x000000ec, 0x00000110, 0x000000ec,
    0x00000140, 0x000000ec, 0x00000158, 0x000000ec,
    0x00000170, 0x000000ec, 0x00000188, 0x000000ec,
    0x000001a0, 0x000000ec
#endif
};
/* .sbss 4 B, size from next symbol */
static u_char DMesTimer[4];
#if DW2_REGION == DW2_REGION_FR
/* .bss 6272 B, size from next symbol */
static u_char DMesPktFont[6272];
#elif DW2_REGION == DW2_REGION_DE
/* .bss 5024 B, size from next symbol */
static u_char DMesPktFont[5024];
#else
/* .bss 3776 B, size from next symbol */
static u_char DMesPktFont[3776];
#endif
