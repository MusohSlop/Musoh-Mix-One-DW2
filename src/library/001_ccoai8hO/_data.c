/* Data of 001_ccoai8hO.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;

/* Unresolved pointer words (kept as numbers; need a binding or a definition elsewhere):
 *   frame_table+0x4: pointer to static __EXCEPTION_TABLE__ of 310_new2.cc (+0x0)
 *   frame_table+0x8: pointer to static __EXCEPTION_TABLE__ of 311_new1.cc (+0x0)
 *   frame_table+0xc: pointer to static __EXCEPTION_TABLE__ of 312_new2.cc (+0x0)
 *   frame_table+0x10: pointer to static __EXCEPTION_TABLE__ of 313_new2.cc (+0x0)
 */

extern u_char __main[];
extern u_char dereg_frame[];
extern u_char reg_frame[];
extern u_char sym__GLOBAL__D_CreateStage__2SRv[] __asm__("_GLOBAL_$D$CreateStage__2SRv");
extern u_char sym__GLOBAL__D__10CBaseScene_m_leaderArray[] __asm__("_GLOBAL_$D$_10CBaseScene$m_leaderArray");
extern u_char sym__GLOBAL__D__13CSceneManager_m_motionArray[] __asm__("_GLOBAL_$D$_13CSceneManager$m_motionArray");
extern u_char sym__GLOBAL__D_g_pad[] __asm__("_GLOBAL_$D$g_pad");
extern u_char sym__GLOBAL__D_g_sprite[] __asm__("_GLOBAL_$D$g_sprite");
extern u_char sym__GLOBAL__F____9type_info[] __asm__("_GLOBAL_$F$_$_9type_info");
extern u_char sym__GLOBAL__F___default_terminate[] __asm__("_GLOBAL_$F$__default_terminate");
extern u_char sym__GLOBAL__F_before__C9type_infoRC9type_info[] __asm__("_GLOBAL_$F$before__C9type_infoRC9type_info");
extern u_char sym__GLOBAL__F_nothrow[] __asm__("_GLOBAL_$F$nothrow");
extern u_char sym__GLOBAL__F_terminate__Fv[] __asm__("_GLOBAL_$F$terminate__Fv");
extern u_char sym__GLOBAL__I_CreateStage__2SRv[] __asm__("_GLOBAL_$I$CreateStage__2SRv");
extern u_char sym__GLOBAL__I_S04_SOLDIER_NUM[] __asm__("_GLOBAL_$I$S04_SOLDIER_NUM");
extern u_char sym__GLOBAL__I__10CBaseScene_m_leaderArray[] __asm__("_GLOBAL_$I$_10CBaseScene$m_leaderArray");
extern u_char sym__GLOBAL__I__13CSceneManager_m_motionArray[] __asm__("_GLOBAL_$I$_13CSceneManager$m_motionArray");
extern u_char sym__GLOBAL__I__2CS_g_matL2C[] __asm__("_GLOBAL_$I$_2CS$g_matL2C");
extern u_char sym__GLOBAL__I__2PU_g_enableAlphaEnv[] __asm__("_GLOBAL_$I$_2PU$g_enableAlphaEnv");
extern u_char sym__GLOBAL__I___14CEulerClothObjRC10CClothDataPC13CBaseModelObjRC15SEulerClothDefs[] __asm__("_GLOBAL_$I$__14CEulerClothObjRC10CClothDataPC13CBaseModelObjRC15SEulerClothDefs");
extern u_char sym__GLOBAL__I_g_SetActiveBuffForEffect__Fii[] __asm__("_GLOBAL_$I$g_SetActiveBuffForEffect__Fii");
extern u_char sym__GLOBAL__I_g_displayInfo[] __asm__("_GLOBAL_$I$g_displayInfo");
extern u_char sym__GLOBAL__I_g_pad[] __asm__("_GLOBAL_$I$g_pad");
extern u_char sym__GLOBAL__I_g_sprite[] __asm__("_GLOBAL_$I$g_sprite");
extern u_char sym__GLOBAL__I_s_flagDefs[] __asm__("_GLOBAL_$I$s_flagDefs");

static u_int frame_table[10];
extern u_int __CTOR_LIST__[15];
extern u_int __DTOR_LIST__[8];
extern u_int __main_reference[1];

/* .data 40 B */
static u_int frame_table[10] = {
#if DW2_REGION == DW2_REGION_FR
    (u_int)sym__GLOBAL__F_terminate__Fv, 0x003cc614, 0x003cc65c, 0x003cc6ac,
    0x003cc6f4, (u_int)sym__GLOBAL__F____9type_info, (u_int)sym__GLOBAL__F_before__C9type_infoRC9type_info, (u_int)sym__GLOBAL__F___default_terminate,
#elif DW2_REGION == DW2_REGION_DE
    (u_int)sym__GLOBAL__F_terminate__Fv, 0x003cc514, 0x003cc55c, 0x003cc5ac,
    0x003cc5f4, (u_int)sym__GLOBAL__F____9type_info, (u_int)sym__GLOBAL__F_before__C9type_infoRC9type_info, (u_int)sym__GLOBAL__F___default_terminate,
#elif DW2_REGION >= DW2_REGION_EU
    (u_int)sym__GLOBAL__F_terminate__Fv, 0x003cc2d4, 0x003cc31c, 0x003cc36c,
    0x003cc3b4, (u_int)sym__GLOBAL__F____9type_info, (u_int)sym__GLOBAL__F_before__C9type_infoRC9type_info, (u_int)sym__GLOBAL__F___default_terminate,
#elif DW2_REGION >= DW2_REGION_US
    (u_int)sym__GLOBAL__F_terminate__Fv, 0x003c89d4, 0x003c8a1c, 0x003c8a6c,
    0x003c8ab4, (u_int)sym__GLOBAL__F____9type_info, (u_int)sym__GLOBAL__F_before__C9type_infoRC9type_info, (u_int)sym__GLOBAL__F___default_terminate,
#else
    (u_int)sym__GLOBAL__F_terminate__Fv, 0x003a3914, 0x003a395c, 0x003a39ac,
    0x003a39f4, (u_int)sym__GLOBAL__F____9type_info, (u_int)sym__GLOBAL__F_before__C9type_infoRC9type_info, (u_int)sym__GLOBAL__F___default_terminate,
#endif
    (u_int)sym__GLOBAL__F_nothrow
};
/* .data 60 B */
u_int __CTOR_LIST__[15] = {
    0x0000000d, (u_int)sym__GLOBAL__I_g_pad, (u_int)sym__GLOBAL__I__10CBaseScene_m_leaderArray, (u_int)sym__GLOBAL__I_g_SetActiveBuffForEffect__Fii,
    (u_int)sym__GLOBAL__I_g_sprite, (u_int)sym__GLOBAL__I_S04_SOLDIER_NUM, (u_int)sym__GLOBAL__I_CreateStage__2SRv, (u_int)sym__GLOBAL__I___14CEulerClothObjRC10CClothDataPC13CBaseModelObjRC15SEulerClothDefs,
    (u_int)sym__GLOBAL__I_s_flagDefs, (u_int)sym__GLOBAL__I__2CS_g_matL2C, (u_int)sym__GLOBAL__I__13CSceneManager_m_motionArray, (u_int)sym__GLOBAL__I__2PU_g_enableAlphaEnv,
    (u_int)sym__GLOBAL__I_g_displayInfo, (u_int)reg_frame
};
/* .data 32 B */
u_int __DTOR_LIST__[8] = {
    0x00000006, (u_int)sym__GLOBAL__D_g_pad, (u_int)sym__GLOBAL__D__10CBaseScene_m_leaderArray, (u_int)sym__GLOBAL__D_g_sprite,
    (u_int)sym__GLOBAL__D_CreateStage__2SRv, (u_int)sym__GLOBAL__D__13CSceneManager_m_motionArray, (u_int)dereg_frame
};
/* .sdata 4 B */
u_int __main_reference[1] = {
    (u_int)__main
};
/* ob.3 (.bss, 24 B): function-local static, defined by its function source */
