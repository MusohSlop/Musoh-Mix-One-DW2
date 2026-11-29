/* Data of 166_CoreShader.cpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


extern u_int sym__2CS_g_matL2C[16] __asm__("_2CS$g_matL2C");
extern u_int sym__2CS_g_vecLightDir[12] __asm__("_2CS$g_vecLightDir");
extern u_int sym__2CS_g_vecLightColor[12] __asm__("_2CS$g_vecLightColor");
extern u_int sym__2CS_g_vecAmbient[4] __asm__("_2CS$g_vecAmbient");
extern u_int sym__2CS_g_matLightDir[16] __asm__("_2CS$g_matLightDir");
extern u_int sym__2CS_g_matLightColor[16] __asm__("_2CS$g_matLightColor");
extern u_int sym__2CS_g_matL2W[16] __asm__("_2CS$g_matL2W");
extern u_int sym__2CS_g_matW2L[16] __asm__("_2CS$g_matW2L");
extern u_int sym__2CS_g_microMatrix[68] __asm__("_2CS$g_microMatrix");
#if DW2_REGION == DW2_REGION_DE
static u_char sym__2CS_g_scissorPlane[64] __asm__("_2CS$g_scissorPlane");
#elif DW2_REGION >= DW2_REGION_US
static u_char sym__2CS_g_scissorPlane[96] __asm__("_2CS$g_scissorPlane");
#else
static u_char sym__2CS_g_scissorPlane[64] __asm__("_2CS$g_scissorPlane");
#endif

/* .data 64 B */
u_int sym__2CS_g_matL2C[16] __asm__("_2CS$g_matL2C") = {
    0
};
/* .data 48 B */
u_int sym__2CS_g_vecLightDir[12] __asm__("_2CS$g_vecLightDir") = {
    0
};
/* .data 48 B */
u_int sym__2CS_g_vecLightColor[12] __asm__("_2CS$g_vecLightColor") = {
    0
};
/* .data 16 B */
u_int sym__2CS_g_vecAmbient[4] __asm__("_2CS$g_vecAmbient") = {
    0
};
/* .data 64 B */
u_int sym__2CS_g_matLightDir[16] __asm__("_2CS$g_matLightDir") = {
    0
};
/* .data 64 B */
u_int sym__2CS_g_matLightColor[16] __asm__("_2CS$g_matLightColor") = {
    0
};
/* .data 64 B */
u_int sym__2CS_g_matL2W[16] __asm__("_2CS$g_matL2W") = {
    0
};
/* .data 64 B */
u_int sym__2CS_g_matW2L[16] __asm__("_2CS$g_matW2L") = {
    0
};
/* .data 272 B */
u_int sym__2CS_g_microMatrix[68] __asm__("_2CS$g_microMatrix") = {
    0
};
#if DW2_REGION == DW2_REGION_DE
/* .bss 64 B, size from next symbol */
static u_char sym__2CS_g_scissorPlane[64] __asm__("_2CS$g_scissorPlane");
#elif DW2_REGION >= DW2_REGION_US
/* .bss 96 B, size from next symbol */
static u_char sym__2CS_g_scissorPlane[96] __asm__("_2CS$g_scissorPlane");
#else
/* .bss 64 B, size from next symbol */
static u_char sym__2CS_g_scissorPlane[64] __asm__("_2CS$g_scissorPlane");
#endif
