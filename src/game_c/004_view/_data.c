/* Data of 004_view.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int GameView[48];
static u_int _nWinCam[56];
extern u_int GsWVMATRIX[16];
extern u_int GsWSMATRIX[16];
extern u_int GsWCMATRIX[16];
extern u_int GsVCMATRIX[16];
extern u_int GsVWMATRIX[16];
static u_int StackViewID[1];
extern u_int ViewDebFlag[1];
extern u_int PROJECTION[1];
extern u_int MAX_XZANG[1];
extern u_int MAX_YZANG[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int pWinCamData[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char pWinCamData[4];
#endif
static u_char pLoseCamData[8];
static u_char StackView[768];
static u_char ViewBaseMATRIX[64];

/* .data 192 B */
static u_int GameView[48] = {
    0x00000000, 0x3f800000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x3f800000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0xc3480000, 0xc47a0000, 0x3f800000,
    0x00000000, 0xc3480000, 0x00000000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x00000000, 0x00000000, 0x00000000, 0x3f800000,
    0x00000000, 0x422627f0
};
/* .data 224 B */
static u_int _nWinCam[56] = {
#if DW2_REGION == DW2_REGION_FR
    0x0000f40d, 0x00000001, 0x0000f40d, 0x00000001,
    0x0000f40e, 0x00000001, 0x0000f40f, 0x00000001,
    0x0000f40f, 0x00000001, 0x0000f40f, 0x00000001,
    0x0000f40f, 0x00000001, 0x0000f40d, 0x00000001,
    0x0000f40f, 0x00000001, 0x0000f40d, 0x00000001,
    0x0000f40d, 0x00000001, 0x0000f40f, 0x00000001,
    0x0000f40d, 0x00000001, 0x0000f40d, 0x00000001,
    0x0000f40d, 0x00000001, 0x0000f40f, 0x00000001,
    0x0000f40f, 0x00000001, 0x0000f40d, 0x00000001,
    0x0000f40f, 0x00000001, 0x0000f40f, 0x00000001,
    0x0000f40d, 0x00000001, 0x0000f40f, 0x00000001,
    0x0000f410, 0x00000001, 0x0000f40f, 0x00000001,
    0x0000f40f, 0x00000001, 0x0000f40f, 0x00000001,
    0x0000f40f, 0x00000001, 0x0000f40d, 0x00000001
#elif DW2_REGION == DW2_REGION_DE
    0x0000f325, 0x00000001, 0x0000f325, 0x00000001,
    0x0000f326, 0x00000001, 0x0000f327, 0x00000001,
    0x0000f327, 0x00000001, 0x0000f327, 0x00000001,
    0x0000f327, 0x00000001, 0x0000f325, 0x00000001,
    0x0000f327, 0x00000001, 0x0000f325, 0x00000001,
    0x0000f325, 0x00000001, 0x0000f327, 0x00000001,
    0x0000f325, 0x00000001, 0x0000f325, 0x00000001,
    0x0000f325, 0x00000001, 0x0000f327, 0x00000001,
    0x0000f327, 0x00000001, 0x0000f325, 0x00000001,
    0x0000f327, 0x00000001, 0x0000f327, 0x00000001,
    0x0000f325, 0x00000001, 0x0000f327, 0x00000001,
    0x0000f328, 0x00000001, 0x0000f327, 0x00000001,
    0x0000f327, 0x00000001, 0x0000f327, 0x00000001,
    0x0000f327, 0x00000001, 0x0000f325, 0x00000001
#elif DW2_REGION >= DW2_REGION_EU
    0x0000e4e1, 0x00000001, 0x0000e4e1, 0x00000001,
    0x0000e4e2, 0x00000001, 0x0000e4e3, 0x00000001,
    0x0000e4e3, 0x00000001, 0x0000e4e3, 0x00000001,
    0x0000e4e3, 0x00000001, 0x0000e4e1, 0x00000001,
    0x0000e4e3, 0x00000001, 0x0000e4e1, 0x00000001,
    0x0000e4e1, 0x00000001, 0x0000e4e3, 0x00000001,
    0x0000e4e1, 0x00000001, 0x0000e4e1, 0x00000001,
    0x0000e4e1, 0x00000001, 0x0000e4e3, 0x00000001,
    0x0000e4e3, 0x00000001, 0x0000e4e1, 0x00000001,
    0x0000e4e3, 0x00000001, 0x0000e4e3, 0x00000001,
    0x0000e4e1, 0x00000001, 0x0000e4e3, 0x00000001,
    0x0000e4e4, 0x00000001, 0x0000e4e3, 0x00000001,
    0x0000e4e3, 0x00000001, 0x0000e4e3, 0x00000001,
    0x0000e4e3, 0x00000001, 0x0000e4e1, 0x00000001
#elif DW2_REGION >= DW2_REGION_US
    0x0000ec78, 0x00000001, 0x0000ec78, 0x00000001,
    0x0000ec79, 0x00000001, 0x0000ec7a, 0x00000001,
    0x0000ec7a, 0x00000001, 0x0000ec7a, 0x00000001,
    0x0000ec7a, 0x00000001, 0x0000ec78, 0x00000001,
    0x0000ec7a, 0x00000001, 0x0000ec78, 0x00000001,
    0x0000ec78, 0x00000001, 0x0000ec7a, 0x00000001,
    0x0000ec78, 0x00000001, 0x0000ec78, 0x00000001,
    0x0000ec78, 0x00000001, 0x0000ec7a, 0x00000001,
    0x0000ec7a, 0x00000001, 0x0000ec78, 0x00000001,
    0x0000ec7a, 0x00000001, 0x0000ec7a, 0x00000001,
    0x0000ec78, 0x00000001, 0x0000ec7a, 0x00000001,
    0x0000ec7b, 0x00000001, 0x0000ec7a, 0x00000001,
    0x0000ec7a, 0x00000001, 0x0000ec7a, 0x00000001,
    0x0000ec7a, 0x00000001, 0x0000ec78, 0x00000001
#else
    0x0000ed5a, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5b, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5a, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5a, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5a, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5a, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5a, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5d, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5c, 0x00000001,
    0x0000ed5c, 0x00000001, 0x0000ed5a, 0x00000001
#endif
};
/* zd.228 (.data, 16 B): function-local static, defined by its function source */
/* yd.229 (.data, 16 B): function-local static, defined by its function source */
/* zd.233 (.data, 16 B): function-local static, defined by its function source */
/* yd.234 (.data, 16 B): function-local static, defined by its function source */
/* view_pos.322 (.data, 16 B): function-local static, defined by its function source */
/* .data 64 B */
u_int GsWVMATRIX[16] = {
    0
};
/* .data 64 B */
u_int GsWSMATRIX[16] = {
    0
};
/* .data 64 B */
u_int GsWCMATRIX[16] = {
    0
};
/* .data 64 B */
u_int GsVCMATRIX[16] = {
    0
};
/* .data 64 B */
u_int GsVWMATRIX[16] = {
    0
};
/* .sdata 4 B */
static u_int StackViewID[1] = {
    0
};
/* .sdata 4 B */
u_int ViewDebFlag[1] = {
    0
};
/* .sdata 4 B */
u_int PROJECTION[1] = {
    0
};
/* .sdata 4 B */
u_int MAX_XZANG[1] = {
    0
};
/* .sdata 4 B */
u_int MAX_YZANG[1] = {
    0
};
/* .sbss 4 B, size from next symbol */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
static u_int pWinCamData[2] __attribute__((aligned(16)));   /* x86-64: declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
#else
static u_char pWinCamData[4];
#endif
/* .sbss 8 B, size from next symbol */
static u_char pLoseCamData[8];
/* .bss 768 B, size from next symbol */
static u_char StackView[768];
/* .bss 64 B, size from next symbol */
static u_char ViewBaseMATRIX[64];
