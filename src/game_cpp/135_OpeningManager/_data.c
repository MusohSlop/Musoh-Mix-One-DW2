/* Data of 135_OpeningManager.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
#endif


extern u_int g_pad[80];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene02[6] __asm__("_16_GLOBAL_$N$g_pad$g_scene02") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene02[3] __asm__("_16_GLOBAL_$N$g_pad$g_scene02");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene03[12] __asm__("_16_GLOBAL_$N$g_pad$g_scene03") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene03[9] __asm__("_16_GLOBAL_$N$g_pad$g_scene03");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene04[8] __asm__("_16_GLOBAL_$N$g_pad$g_scene04") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene04[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene04");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene07[54] __asm__("_16_GLOBAL_$N$g_pad$g_scene07") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene07[29] __asm__("_16_GLOBAL_$N$g_pad$g_scene07");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene08[40] __asm__("_16_GLOBAL_$N$g_pad$g_scene08") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene08[23] __asm__("_16_GLOBAL_$N$g_pad$g_scene08");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene09[8] __asm__("_16_GLOBAL_$N$g_pad$g_scene09") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene09[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene09");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene10[12] __asm__("_16_GLOBAL_$N$g_pad$g_scene10") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene10[8] __asm__("_16_GLOBAL_$N$g_pad$g_scene10");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *sym__16_GLOBAL__N_g_pad_g_sceneTable[11] __asm__("_16_GLOBAL_$N$g_pad$g_sceneTable");
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_sceneTable[11] __asm__("_16_GLOBAL_$N$g_pad$g_sceneTable");
#endif
extern u_int sym__16_GLOBAL__N_g_pad_g_viewInfo[60] __asm__("_16_GLOBAL_$N$g_pad$g_viewInfo");
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int g_gsDBuff[284] __attribute__((aligned(16)));
#else
extern u_int g_gsDBuff[140];
#endif
extern u_int g_nActiveBuff[1];
extern u_int g_nSceneID[1];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int g_pDmaVif[2] __attribute__((aligned(16)));
#else
extern u_int g_pDmaVif[1];
#endif
extern u_int sym__16_GLOBAL__N_g_pad_g_nScreenCaptureNum[1] __asm__("_16_GLOBAL_$N$g_pad$g_nScreenCaptureNum");
extern u_int sym__16_GLOBAL__N_g_pad_g_nScreenHeight[1] __asm__("_16_GLOBAL_$N$g_pad$g_nScreenHeight");
extern u_int sym__16_GLOBAL__N_g_pad_g_nWaitCount[1] __asm__("_16_GLOBAL_$N$g_pad$g_nWaitCount");
extern u_int sym__16_GLOBAL__N_g_pad_g_fAspect[1] __asm__("_16_GLOBAL_$N$g_pad$g_fAspect");
extern u_int sym__16_GLOBAL__N_g_pad_g_fMaxZ[1] __asm__("_16_GLOBAL_$N$g_pad$g_fMaxZ");
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_pScene[2] __asm__("_16_GLOBAL_$N$g_pad$g_pScene") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_pScene[1] __asm__("_16_GLOBAL_$N$g_pad$g_pScene");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene00[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene00") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene00[2] __asm__("_16_GLOBAL_$N$g_pad$g_scene00");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene01[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene01") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene01[2] __asm__("_16_GLOBAL_$N$g_pad$g_scene01");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene05[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene05") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene05[2] __asm__("_16_GLOBAL_$N$g_pad$g_scene05");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_scene06[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene06") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_scene06[2] __asm__("_16_GLOBAL_$N$g_pad$g_scene06");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern char *sym__16_GLOBAL__N_g_pad_g_pSettingFileName[1] __asm__("_16_GLOBAL_$N$g_pad$g_pSettingFileName");
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_pSettingFileName[1] __asm__("_16_GLOBAL_$N$g_pad$g_pSettingFileName");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
extern u_int sym__16_GLOBAL__N_g_pad_g_pDisplayList[4] __asm__("_16_GLOBAL_$N$g_pad$g_pDisplayList") __attribute__((aligned(16)));
#else
extern u_int sym__16_GLOBAL__N_g_pad_g_pDisplayList[2] __asm__("_16_GLOBAL_$N$g_pad$g_pDisplayList");
#endif
extern u_int sym__16_GLOBAL__N_g_pad_g_nVSyncHandlerID[1] __asm__("_16_GLOBAL_$N$g_pad$g_nVSyncHandlerID");
extern u_char sym__16_GLOBAL__N_g_pad_g_nPixelFormat[2] __asm__("_16_GLOBAL_$N$g_pad$g_nPixelFormat");
extern u_int sym__16_GLOBAL__N_g_pad_nOffsetX[1] __asm__("_16_GLOBAL_$N$g_pad$nOffsetX");
extern u_int sym__16_GLOBAL__N_g_pad_nOffsetY[1] __asm__("_16_GLOBAL_$N$g_pad$nOffsetY");
extern u_int sym__16_GLOBAL__N_g_pad_g_nVSyncCount[1] __asm__("_16_GLOBAL_$N$g_pad$g_nVSyncCount");
extern u_int sym__16_GLOBAL__N_g_pad_nSceneTime[1] __asm__("_16_GLOBAL_$N$g_pad$nSceneTime");
extern u_int sym__16_GLOBAL__N_g_pad_nSceneWeather[1] __asm__("_16_GLOBAL_$N$g_pad$nSceneWeather");

/* .data 320 B */
u_int g_pad[80] = {
    0
};
/* .data 12 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene02[6] __asm__("_16_GLOBAL_$N$g_pad$g_scene02") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene02[3] __asm__("_16_GLOBAL_$N$g_pad$g_scene02") = {
    0
};
#endif
/* .data 36 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene03[12] __asm__("_16_GLOBAL_$N$g_pad$g_scene03") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene03[9] __asm__("_16_GLOBAL_$N$g_pad$g_scene03") = {
    0
};
#endif
/* .data 16 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene04[8] __asm__("_16_GLOBAL_$N$g_pad$g_scene04") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene04[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene04") = {
    0
};
#endif
/* .data 116 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene07[54] __asm__("_16_GLOBAL_$N$g_pad$g_scene07") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene07[29] __asm__("_16_GLOBAL_$N$g_pad$g_scene07") = {
    0
};
#endif
/* .data 92 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene08[40] __asm__("_16_GLOBAL_$N$g_pad$g_scene08") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene08[23] __asm__("_16_GLOBAL_$N$g_pad$g_scene08") = {
    0
};
#endif
/* .data 16 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene09[8] __asm__("_16_GLOBAL_$N$g_pad$g_scene09") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene09[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene09") = {
    0
};
#endif
/* .data 32 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene10[12] __asm__("_16_GLOBAL_$N$g_pad$g_scene10") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene10[8] __asm__("_16_GLOBAL_$N$g_pad$g_scene10") = {
    0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .data 44 B */
void *sym__16_GLOBAL__N_g_pad_g_sceneTable[11] __asm__("_16_GLOBAL_$N$g_pad$g_sceneTable") = {
    sym__16_GLOBAL__N_g_pad_g_scene00, sym__16_GLOBAL__N_g_pad_g_scene01, sym__16_GLOBAL__N_g_pad_g_scene02, sym__16_GLOBAL__N_g_pad_g_scene03,
    sym__16_GLOBAL__N_g_pad_g_scene04, sym__16_GLOBAL__N_g_pad_g_scene05, sym__16_GLOBAL__N_g_pad_g_scene06, sym__16_GLOBAL__N_g_pad_g_scene07,
    sym__16_GLOBAL__N_g_pad_g_scene08, sym__16_GLOBAL__N_g_pad_g_scene09, sym__16_GLOBAL__N_g_pad_g_scene10
};
#else
/* .data 44 B */
u_int sym__16_GLOBAL__N_g_pad_g_sceneTable[11] __asm__("_16_GLOBAL_$N$g_pad$g_sceneTable") = {
    (u_int)sym__16_GLOBAL__N_g_pad_g_scene00, (u_int)sym__16_GLOBAL__N_g_pad_g_scene01, (u_int)sym__16_GLOBAL__N_g_pad_g_scene02, (u_int)sym__16_GLOBAL__N_g_pad_g_scene03,
    (u_int)sym__16_GLOBAL__N_g_pad_g_scene04, (u_int)sym__16_GLOBAL__N_g_pad_g_scene05, (u_int)sym__16_GLOBAL__N_g_pad_g_scene06, (u_int)sym__16_GLOBAL__N_g_pad_g_scene07,
    (u_int)sym__16_GLOBAL__N_g_pad_g_scene08, (u_int)sym__16_GLOBAL__N_g_pad_g_scene09, (u_int)sym__16_GLOBAL__N_g_pad_g_scene10
};
#endif
/* .data 240 B */
u_int sym__16_GLOBAL__N_g_pad_g_viewInfo[60] __asm__("_16_GLOBAL_$N$g_pad$g_viewInfo") = {
    0
};
/* .data 560 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 576 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int g_gsDBuff[284] __attribute__((aligned(16))) = {
    0
};
#else
u_int g_gsDBuff[140] = {
    0
};
#endif
/* .sdata 4 B */
u_int g_nActiveBuff[1] = {
    0
};
/* .sdata 4 B */
u_int g_nSceneID[1] = {
    0
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int g_pDmaVif[2] __attribute__((aligned(16))) = {
    0
};
#else
u_int g_pDmaVif[1] = {
    0
};
#endif
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_g_nScreenCaptureNum[1] __asm__("_16_GLOBAL_$N$g_pad$g_nScreenCaptureNum") = {
    0
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_g_nScreenHeight[1] __asm__("_16_GLOBAL_$N$g_pad$g_nScreenHeight") = {
#if DW2_REGION >= DW2_REGION_EU
    0x00000100
#else
    0x000001c0
#endif
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_g_nWaitCount[1] __asm__("_16_GLOBAL_$N$g_pad$g_nWaitCount") = {
    0x00000002
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_g_fAspect[1] __asm__("_16_GLOBAL_$N$g_pad$g_fAspect") = {
    0x3f800000
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_g_fMaxZ[1] __asm__("_16_GLOBAL_$N$g_pad$g_fMaxZ") = {
    0x4afffffe
};
/* .sdata 4 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 8 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__16_GLOBAL__N_g_pad_g_pScene[2] __asm__("_16_GLOBAL_$N$g_pad$g_pScene") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_pScene[1] __asm__("_16_GLOBAL_$N$g_pad$g_pScene") = {
    0
};
#endif
/* .sdata 8 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene00[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene00") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene00[2] __asm__("_16_GLOBAL_$N$g_pad$g_scene00") = {
    0
};
#endif
/* .sdata 8 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene01[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene01") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene01[2] __asm__("_16_GLOBAL_$N$g_pad$g_scene01") = {
    0
};
#endif
/* .sdata 8 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene05[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene05") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene05[2] __asm__("_16_GLOBAL_$N$g_pad$g_scene05") = {
    0
};
#endif
/* .sdata 8 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
u_int sym__16_GLOBAL__N_g_pad_g_scene06[4] __asm__("_16_GLOBAL_$N$g_pad$g_scene06") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_scene06[2] __asm__("_16_GLOBAL_$N$g_pad$g_scene06") = {
    0
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .sdata 4 B */
char *sym__16_GLOBAL__N_g_pad_g_pSettingFileName[1] __asm__("_16_GLOBAL_$N$g_pad$g_pSettingFileName") = {
    "setting.txt"
};
#else
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_g_pSettingFileName[1] __asm__("_16_GLOBAL_$N$g_pad$g_pSettingFileName") = {
    (u_int)"setting.txt"
};
#endif
/* .sdata 8 B */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* x86-64: room for the 64-bit object, declared up to 16 bytes (tools/pc_port/m64_extern_sizes.py) */
u_int sym__16_GLOBAL__N_g_pad_g_pDisplayList[4] __asm__("_16_GLOBAL_$N$g_pad$g_pDisplayList") __attribute__((aligned(16))) = {
    0
};
#else
u_int sym__16_GLOBAL__N_g_pad_g_pDisplayList[2] __asm__("_16_GLOBAL_$N$g_pad$g_pDisplayList") = {
    0
};
#endif
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_g_nVSyncHandlerID[1] __asm__("_16_GLOBAL_$N$g_pad$g_nVSyncHandlerID") = {
    0
};
/* .sdata 2 B */
u_char sym__16_GLOBAL__N_g_pad_g_nPixelFormat[2] __asm__("_16_GLOBAL_$N$g_pad$g_nPixelFormat") = {
    0x00, 0x00
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_nOffsetX[1] __asm__("_16_GLOBAL_$N$g_pad$nOffsetX") = {
    0
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_nOffsetY[1] __asm__("_16_GLOBAL_$N$g_pad$nOffsetY") = {
    0
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_g_nVSyncCount[1] __asm__("_16_GLOBAL_$N$g_pad$g_nVSyncCount") = {
    0
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_nSceneTime[1] __asm__("_16_GLOBAL_$N$g_pad$nSceneTime") = {
    0
};
/* .sdata 4 B */
u_int sym__16_GLOBAL__N_g_pad_nSceneWeather[1] __asm__("_16_GLOBAL_$N$g_pad$nSceneWeather") = {
    0
};
#if DW2_REGION == DW2_REGION_FR
/* 0x3e7bc8 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7bc8[7] = "FINE)\n";
/* 0x3e7bd0 .sdata 8 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7bd0[8] = "CLOUD)\n";
/* 0x3e7bd8 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7bd8[7] = "RAIN)\n";
/* 0x3e7be0 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7be0[7] = "SNOW)\n";
/* 0x3e7be8 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7be8[7] = "POINT\n";
/* 0x3e7bf0 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7bf0[7] = "ORTHO\n";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3e79e8 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e79e8[7] = "FINE)\n";
/* 0x3e79f0 .sdata 8 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e79f0[8] = "CLOUD)\n";
/* 0x3e79f8 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e79f8[7] = "RAIN)\n";
/* 0x3e7a00 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a00[7] = "SNOW)\n";
/* 0x3e7a08 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a08[7] = "POINT\n";
/* 0x3e7a10 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e7a10[7] = "ORTHO\n";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3e6430 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6430[7] = "FINE)\n";
/* 0x3e6438 .sdata 8 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6438[8] = "CLOUD)\n";
/* 0x3e6440 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6440[7] = "RAIN)\n";
/* 0x3e6448 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6448[7] = "SNOW)\n";
/* 0x3e6450 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6450[7] = "POINT\n";
/* 0x3e6458 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e6458[7] = "ORTHO\n";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3e2a70 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2a70[7] = "FINE)\n";
/* 0x3e2a78 .sdata 8 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2a78[8] = "CLOUD)\n";
/* 0x3e2a80 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2a80[7] = "RAIN)\n";
/* 0x3e2a88 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2a88[7] = "SNOW)\n";
/* 0x3e2a90 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2a90[7] = "POINT\n";
/* 0x3e2a98 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3e2a98[7] = "ORTHO\n";
#else
/* 0x3bc9b0 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc9b0[7] = "FINE)\n";
/* 0x3bc9b8 .sdata 8 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc9b8[8] = "CLOUD)\n";
/* 0x3bc9c0 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc9c0[7] = "RAIN)\n";
/* 0x3bc9c8 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc9c8[7] = "SNOW)\n";
/* 0x3bc9d0 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc9d0[7] = "POINT\n";
/* 0x3bc9d8 .sdata 7 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
char anon_3bc9d8[7] = "ORTHO\n";
#endif
