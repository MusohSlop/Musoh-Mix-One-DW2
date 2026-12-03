/* Data of data-only PtrArray.hpp (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct __dw2_vte { short delta, index; void *fn; };   /* cxx_virtual.py's vtable entry */
#endif

extern u_char AddChunkAlphaPacket__10CPlaneObj2PUiP15CTextureManager[];
extern u_char AddChunkAlphaPacket__12CFixModelObjPUiP15CTextureManager[];
extern u_char AddChunkAlphaPacket__13CBaseModelObjPUiP15CTextureManager[];
extern u_char AddChunkAlphaPacket__13CFixModelObj2PUiP15CTextureManager[];
extern u_char AddChunkAlphaPacket__14CLightModelObjPUiP15CTextureManager[];
extern u_char AddChunkAlphaPacket__6CLocusPUiP15CTextureManager[];
extern u_char AddChunkAlphaPacket__9CEffect3DPUiP15CTextureManager[];
extern u_char AddChunkAlphaPacket__9CHumanObjPUiP15CTextureManager[];
extern u_char AddChunkAlphaPacket__9CModelObjPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__10CPlaneObj2PUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__12CFixModelObjPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__13CBaseModelObjPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__13CFixModelObj2PUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__14CLightModelObjPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__6CLocusPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__9CEffect3DPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__9CHumanObjPUiP15CTextureManager[];
extern u_char AddChunkNormalPacket__9CModelObjPUiP15CTextureManager[];
extern u_char AddChunkShadowPacket__14CLightModelObjPUiPA3_f[];
extern u_char AddChunkShadowPacket__8CBaseObjPUiPA3_f[];
extern u_char AddChunkShadowPacket__9CHumanObjPUiPA3_f[];
extern u_char AddChunk__13CBaseModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager[];
extern u_char AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager[];
extern u_char AddChunk__9CModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager[];
extern u_char AddTextureFromDIB__15CTextureManagerPCc[];
extern u_char AddTextureFromFTX__13CM2TexManagerPUI80[];
extern u_char Clear__10CBaseScene[];
extern u_char Clear__15CTextureManager[];
extern u_char ClipTest__8CBaseObjR7CMatrix[];
extern u_char CreateFromSDF__13CSceneManagerPUI80[];
extern u_char CreateFromSdfReader__13CSceneManager[];
extern u_char Create__10CBaseSceness[];
extern u_char Finish__8CScene01[];
extern u_char Finish__8CScene02[];
extern u_char Finish__8CScene03[];
extern u_char Finish__8CScene05[];
extern u_char Finish__8CScene06[];
extern u_char Finish__8CScene07[];
extern u_char Finish__8CScene08[];
extern u_char Finish__8CScene09[];
extern u_char Finish__8CScene10[];
extern u_char Init__15CTextureManagerii[];
extern u_char Init__8CScene01RC13_SOpeningInfo[];
extern u_char Init__8CScene02RC13_SOpeningInfo[];
extern u_char Init__8CScene03RC13_SOpeningInfo[];
extern u_char Init__8CScene05RC13_SOpeningInfo[];
extern u_char Init__8CScene06RC13_SOpeningInfo[];
extern u_char Init__8CScene07RC13_SOpeningInfo[];
extern u_char Init__8CScene08RC13_SOpeningInfo[];
extern u_char Init__8CScene09RC13_SOpeningInfo[];
extern u_char Init__8CScene10RC13_SOpeningInfo[];
extern u_char ReadFromSDF__13CSceneManagerPCc[];
extern u_char RenderScene__10CBaseScenePUi[];
extern u_char RenderScene__8CScene06PUi[];
extern u_char RenderScene__8CScene07PUi[];
extern u_char RenderScene__8CScene09PUi[];
extern u_char SetBaseFrame__13CBaseModelObj[];
extern u_char SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader[];
extern u_char SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader[];
extern u_char SetDisplayInfo__13CSceneManageriiiiffs[];
extern u_char Update__10CPlaneObj2[];
extern u_char Update__13CBaseModelObj[];
extern u_char Update__14CLightModelObj[];
extern u_char Update__6CLocus[];
extern u_char Update__8CScene01[];
extern u_char Update__8CScene02[];
extern u_char Update__8CScene03[];
extern u_char Update__8CScene05[];
extern u_char Update__8CScene06[];
extern u_char Update__8CScene07[];
extern u_char Update__8CScene08[];
extern u_char Update__8CScene09[];
extern u_char Update__8CScene10[];
extern u_char Update__9CEffect3D[];
extern u_char Update__9CHorseObj[];
extern u_char Update__9CHumanObj[];
extern u_char __pure_virtual[];
extern u_char __tf10CPlaneObj2[];
extern u_char __tf12CFixModelObj[];
extern u_char __tf13CBaseModelObj[];
extern u_char __tf13CFixModelObj2[];
extern u_char __tf13CM2TexManager[];
extern u_char __tf14CLightModelObj[];
extern u_char __tf6CLocus[];
extern u_char __tf8CBaseObj[];
extern u_char __tf8CScene01[];
extern u_char __tf8CScene02[];
extern u_char __tf8CScene03[];
extern u_char __tf8CScene05[];
extern u_char __tf8CScene06[];
extern u_char __tf8CScene07[];
extern u_char __tf8CScene08[];
extern u_char __tf8CScene09[];
extern u_char __tf8CScene10[];
extern u_char __tf9CEffect3D[];
extern u_char __tf9CHorseObj[];
extern u_char __tf9CHumanObj[];
extern u_char __tf9CModelObj[];
extern u_char sym____10CPlaneObj2[] __asm__("_$_10CPlaneObj2");
extern u_char sym____12CFixModelObj[] __asm__("_$_12CFixModelObj");
extern u_char sym____13CBaseModelObj[] __asm__("_$_13CBaseModelObj");
extern u_char sym____13CFixModelObj2[] __asm__("_$_13CFixModelObj2");
extern u_char sym____13CM2TexManager[] __asm__("_$_13CM2TexManager");
extern u_char sym____14CLightModelObj[] __asm__("_$_14CLightModelObj");
extern u_char sym____6CLocus[] __asm__("_$_6CLocus");
extern u_char sym____8CBaseObj[] __asm__("_$_8CBaseObj");
extern u_char sym____8CScene01[] __asm__("_$_8CScene01");
extern u_char sym____8CScene02[] __asm__("_$_8CScene02");
extern u_char sym____8CScene03[] __asm__("_$_8CScene03");
extern u_char sym____8CScene05[] __asm__("_$_8CScene05");
extern u_char sym____8CScene06[] __asm__("_$_8CScene06");
extern u_char sym____8CScene07[] __asm__("_$_8CScene07");
extern u_char sym____8CScene08[] __asm__("_$_8CScene08");
extern u_char sym____8CScene09[] __asm__("_$_8CScene09");
extern u_char sym____8CScene10[] __asm__("_$_8CScene10");
extern u_char sym____9CEffect3D[] __asm__("_$_9CEffect3D");
extern u_char sym____9CHorseObj[] __asm__("_$_9CHorseObj");
extern u_char sym____9CHumanObj[] __asm__("_$_9CHumanObj");
extern u_char sym____9CModelObj[] __asm__("_$_9CModelObj");

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_9CEffect3D[7] __asm__("_vt$9CEffect3D");
#else
extern const u_int sym__vt_9CEffect3D[14] __asm__("_vt$9CEffect3D");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_6CLocus[7] __asm__("_vt$6CLocus");
#else
extern const u_int sym__vt_6CLocus[14] __asm__("_vt$6CLocus");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene01[12] __asm__("_vt$8CScene01");
#else
extern const u_int sym__vt_8CScene01[24] __asm__("_vt$8CScene01");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene02[12] __asm__("_vt$8CScene02");
#else
extern const u_int sym__vt_8CScene02[24] __asm__("_vt$8CScene02");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene03[12] __asm__("_vt$8CScene03");
#else
extern const u_int sym__vt_8CScene03[24] __asm__("_vt$8CScene03");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene05[12] __asm__("_vt$8CScene05");
#else
extern const u_int sym__vt_8CScene05[24] __asm__("_vt$8CScene05");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene06[12] __asm__("_vt$8CScene06");
#else
extern const u_int sym__vt_8CScene06[24] __asm__("_vt$8CScene06");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene07[12] __asm__("_vt$8CScene07");
#else
extern const u_int sym__vt_8CScene07[24] __asm__("_vt$8CScene07");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene08[12] __asm__("_vt$8CScene08");
#else
extern const u_int sym__vt_8CScene08[24] __asm__("_vt$8CScene08");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene09[12] __asm__("_vt$8CScene09");
#else
extern const u_int sym__vt_8CScene09[24] __asm__("_vt$8CScene09");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CScene10[12] __asm__("_vt$8CScene10");
#else
extern const u_int sym__vt_8CScene10[24] __asm__("_vt$8CScene10");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_9CHorseObj[11] __asm__("_vt$9CHorseObj");
#else
extern const u_int sym__vt_9CHorseObj[22] __asm__("_vt$9CHorseObj");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_9CHumanObj[11] __asm__("_vt$9CHumanObj");
#else
extern const u_int sym__vt_9CHumanObj[22] __asm__("_vt$9CHumanObj");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_10CPlaneObj2[7] __asm__("_vt$10CPlaneObj2");
#else
extern const u_int sym__vt_10CPlaneObj2[14] __asm__("_vt$10CPlaneObj2");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_13CM2TexManager[6] __asm__("_vt$13CM2TexManager");
#else
extern const u_int sym__vt_13CM2TexManager[12] __asm__("_vt$13CM2TexManager");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_9CModelObj[11] __asm__("_vt$9CModelObj");
#else
extern const u_int sym__vt_9CModelObj[22] __asm__("_vt$9CModelObj");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_14CLightModelObj[11] __asm__("_vt$14CLightModelObj");
#else
extern const u_int sym__vt_14CLightModelObj[22] __asm__("_vt$14CLightModelObj");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_13CBaseModelObj[11] __asm__("_vt$13CBaseModelObj");
#else
extern const u_int sym__vt_13CBaseModelObj[22] __asm__("_vt$13CBaseModelObj");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_13CFixModelObj2[4] __asm__("_vt$13CFixModelObj2");
#else
extern const u_int sym__vt_13CFixModelObj2[8] __asm__("_vt$13CFixModelObj2");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_12CFixModelObj[4] __asm__("_vt$12CFixModelObj");
#else
extern const u_int sym__vt_12CFixModelObj[8] __asm__("_vt$12CFixModelObj");
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern const struct __dw2_vte sym__vt_8CBaseObj[7] __asm__("_vt$8CBaseObj");
#else
extern const u_int sym__vt_8CBaseObj[14] __asm__("_vt$8CBaseObj");
#endif
static u_char sym__16_GLOBAL__N_g_pad_g_fDelta[4] __asm__("_16_GLOBAL_$N$g_pad$g_fDelta");
static u_char vOldLegPosition[32];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 56 B */
const struct __dw2_vte sym__vt_9CEffect3D[7] __asm__("_vt$9CEffect3D") = {
    { 0, 0, __tf9CEffect3D }, { 0, 0, sym____9CEffect3D },
    { 0, 0, Update__9CEffect3D }, { 0, 0, AddChunkNormalPacket__9CEffect3DPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__9CEffect3DPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__8CBaseObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }
};
#else
/* .rodata 56 B */
const u_int sym__vt_9CEffect3D[14] __asm__("_vt$9CEffect3D") = {
    0x00000000, (u_int)__tf9CEffect3D, 0x00000000, (u_int)sym____9CEffect3D,
    0x00000000, (u_int)Update__9CEffect3D, 0x00000000, (u_int)AddChunkNormalPacket__9CEffect3DPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__9CEffect3DPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__8CBaseObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 56 B */
const struct __dw2_vte sym__vt_6CLocus[7] __asm__("_vt$6CLocus") = {
    { 0, 0, __tf6CLocus }, { 0, 0, sym____6CLocus },
    { 0, 0, Update__6CLocus }, { 0, 0, AddChunkNormalPacket__6CLocusPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__6CLocusPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__8CBaseObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }
};
#else
/* .rodata 56 B */
const u_int sym__vt_6CLocus[14] __asm__("_vt$6CLocus") = {
    0x00000000, (u_int)__tf6CLocus, 0x00000000, (u_int)sym____6CLocus,
    0x00000000, (u_int)Update__6CLocus, 0x00000000, (u_int)AddChunkNormalPacket__6CLocusPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__6CLocusPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__8CBaseObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene01[12] __asm__("_vt$8CScene01") = {
    { 0, 0, __tf8CScene01 }, { 0, 0, sym____8CScene01 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene01 },
    { 0, 0, RenderScene__10CBaseScenePUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene01RC13_SOpeningInfo }, { 0, 0, Finish__8CScene01 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene01[24] __asm__("_vt$8CScene01") = {
    0x00000000, (u_int)__tf8CScene01, 0x00000000, (u_int)sym____8CScene01,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene01,
    0x00000000, (u_int)RenderScene__10CBaseScenePUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene01RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene01
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene02[12] __asm__("_vt$8CScene02") = {
    { 0, 0, __tf8CScene02 }, { 0, 0, sym____8CScene02 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene02 },
    { 0, 0, RenderScene__10CBaseScenePUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene02RC13_SOpeningInfo }, { 0, 0, Finish__8CScene02 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene02[24] __asm__("_vt$8CScene02") = {
    0x00000000, (u_int)__tf8CScene02, 0x00000000, (u_int)sym____8CScene02,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene02,
    0x00000000, (u_int)RenderScene__10CBaseScenePUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene02RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene02
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene03[12] __asm__("_vt$8CScene03") = {
    { 0, 0, __tf8CScene03 }, { 0, 0, sym____8CScene03 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene03 },
    { 0, 0, RenderScene__10CBaseScenePUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene03RC13_SOpeningInfo }, { 0, 0, Finish__8CScene03 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene03[24] __asm__("_vt$8CScene03") = {
    0x00000000, (u_int)__tf8CScene03, 0x00000000, (u_int)sym____8CScene03,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene03,
    0x00000000, (u_int)RenderScene__10CBaseScenePUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene03RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene03
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene05[12] __asm__("_vt$8CScene05") = {
    { 0, 0, __tf8CScene05 }, { 0, 0, sym____8CScene05 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene05 },
    { 0, 0, RenderScene__10CBaseScenePUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene05RC13_SOpeningInfo }, { 0, 0, Finish__8CScene05 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene05[24] __asm__("_vt$8CScene05") = {
    0x00000000, (u_int)__tf8CScene05, 0x00000000, (u_int)sym____8CScene05,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene05,
    0x00000000, (u_int)RenderScene__10CBaseScenePUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene05RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene05
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene06[12] __asm__("_vt$8CScene06") = {
    { 0, 0, __tf8CScene06 }, { 0, 0, sym____8CScene06 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene06 },
    { 0, 0, RenderScene__8CScene06PUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene06RC13_SOpeningInfo }, { 0, 0, Finish__8CScene06 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene06[24] __asm__("_vt$8CScene06") = {
    0x00000000, (u_int)__tf8CScene06, 0x00000000, (u_int)sym____8CScene06,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene06,
    0x00000000, (u_int)RenderScene__8CScene06PUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene06RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene06
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene07[12] __asm__("_vt$8CScene07") = {
    { 0, 0, __tf8CScene07 }, { 0, 0, sym____8CScene07 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene07 },
    { 0, 0, RenderScene__8CScene07PUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene07RC13_SOpeningInfo }, { 0, 0, Finish__8CScene07 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene07[24] __asm__("_vt$8CScene07") = {
    0x00000000, (u_int)__tf8CScene07, 0x00000000, (u_int)sym____8CScene07,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene07,
    0x00000000, (u_int)RenderScene__8CScene07PUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene07RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene07
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene08[12] __asm__("_vt$8CScene08") = {
    { 0, 0, __tf8CScene08 }, { 0, 0, sym____8CScene08 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene08 },
    { 0, 0, RenderScene__10CBaseScenePUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene08RC13_SOpeningInfo }, { 0, 0, Finish__8CScene08 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene08[24] __asm__("_vt$8CScene08") = {
    0x00000000, (u_int)__tf8CScene08, 0x00000000, (u_int)sym____8CScene08,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene08,
    0x00000000, (u_int)RenderScene__10CBaseScenePUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene08RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene08
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene09[12] __asm__("_vt$8CScene09") = {
    { 0, 0, __tf8CScene09 }, { 0, 0, sym____8CScene09 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene09 },
    { 0, 0, RenderScene__8CScene09PUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene09RC13_SOpeningInfo }, { 0, 0, Finish__8CScene09 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene09[24] __asm__("_vt$8CScene09") = {
    0x00000000, (u_int)__tf8CScene09, 0x00000000, (u_int)sym____8CScene09,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene09,
    0x00000000, (u_int)RenderScene__8CScene09PUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene09RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene09
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 96 B */
const struct __dw2_vte sym__vt_8CScene10[12] __asm__("_vt$8CScene10") = {
    { 0, 0, __tf8CScene10 }, { 0, 0, sym____8CScene10 },
    { 0, 0, SetDisplayInfo__13CSceneManageriiiiffs }, { 0, 0, Create__10CBaseSceness },
    { 0, 0, Clear__10CBaseScene }, { 0, 0, ReadFromSDF__13CSceneManagerPCc },
    { 0, 0, CreateFromSDF__13CSceneManagerPUI80 }, { 0, 0, Update__8CScene10 },
    { 0, 0, RenderScene__8CScene09PUi }, { 0, 0, CreateFromSdfReader__13CSceneManager },
    { 0, 0, Init__8CScene10RC13_SOpeningInfo }, { 0, 0, Finish__8CScene10 }
};
#else
/* .rodata 96 B */
const u_int sym__vt_8CScene10[24] __asm__("_vt$8CScene10") = {
    0x00000000, (u_int)__tf8CScene10, 0x00000000, (u_int)sym____8CScene10,
    0x00000000, (u_int)SetDisplayInfo__13CSceneManageriiiiffs, 0x00000000, (u_int)Create__10CBaseSceness,
    0x00000000, (u_int)Clear__10CBaseScene, 0x00000000, (u_int)ReadFromSDF__13CSceneManagerPCc,
    0x00000000, (u_int)CreateFromSDF__13CSceneManagerPUI80, 0x00000000, (u_int)Update__8CScene10,
    0x00000000, (u_int)RenderScene__8CScene09PUi, 0x00000000, (u_int)CreateFromSdfReader__13CSceneManager,
    0x00000000, (u_int)Init__8CScene10RC13_SOpeningInfo, 0x00000000, (u_int)Finish__8CScene10
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 88 B */
const struct __dw2_vte sym__vt_9CHorseObj[11] __asm__("_vt$9CHorseObj") = {
    { 0, 0, __tf9CHorseObj }, { 0, 0, sym____9CHorseObj },
    { 0, 0, Update__9CHorseObj }, { 0, 0, AddChunkNormalPacket__14CLightModelObjPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__14CLightModelObjPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__14CLightModelObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }, { 0, 0, AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager },
    { 0, 0, SetBaseFrame__13CBaseModelObj }, { 0, 0, SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader },
    { 0, 0, SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader }
};
#else
/* .rodata 88 B */
const u_int sym__vt_9CHorseObj[22] __asm__("_vt$9CHorseObj") = {
    0x00000000, (u_int)__tf9CHorseObj, 0x00000000, (u_int)sym____9CHorseObj,
    0x00000000, (u_int)Update__9CHorseObj, 0x00000000, (u_int)AddChunkNormalPacket__14CLightModelObjPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__14CLightModelObjPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__14CLightModelObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix, 0x00000000, (u_int)AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager,
    0x00000000, (u_int)SetBaseFrame__13CBaseModelObj, 0x00000000, (u_int)SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader,
    0x00000000, (u_int)SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 88 B */
const struct __dw2_vte sym__vt_9CHumanObj[11] __asm__("_vt$9CHumanObj") = {
    { 0, 0, __tf9CHumanObj }, { 0, 0, sym____9CHumanObj },
    { 0, 0, Update__9CHumanObj }, { 0, 0, AddChunkNormalPacket__9CHumanObjPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__9CHumanObjPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__9CHumanObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }, { 0, 0, AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager },
    { 0, 0, SetBaseFrame__13CBaseModelObj }, { 0, 0, SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader },
    { 0, 0, SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader }
};
#else
/* .rodata 88 B */
const u_int sym__vt_9CHumanObj[22] __asm__("_vt$9CHumanObj") = {
    0x00000000, (u_int)__tf9CHumanObj, 0x00000000, (u_int)sym____9CHumanObj,
    0x00000000, (u_int)Update__9CHumanObj, 0x00000000, (u_int)AddChunkNormalPacket__9CHumanObjPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__9CHumanObjPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__9CHumanObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix, 0x00000000, (u_int)AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager,
    0x00000000, (u_int)SetBaseFrame__13CBaseModelObj, 0x00000000, (u_int)SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader,
    0x00000000, (u_int)SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 56 B */
const struct __dw2_vte sym__vt_10CPlaneObj2[7] __asm__("_vt$10CPlaneObj2") = {
    { 0, 0, __tf10CPlaneObj2 }, { 0, 0, sym____10CPlaneObj2 },
    { 0, 0, Update__10CPlaneObj2 }, { 0, 0, AddChunkNormalPacket__10CPlaneObj2PUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__10CPlaneObj2PUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__8CBaseObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }
};
#else
/* .rodata 56 B */
const u_int sym__vt_10CPlaneObj2[14] __asm__("_vt$10CPlaneObj2") = {
    0x00000000, (u_int)__tf10CPlaneObj2, 0x00000000, (u_int)sym____10CPlaneObj2,
    0x00000000, (u_int)Update__10CPlaneObj2, 0x00000000, (u_int)AddChunkNormalPacket__10CPlaneObj2PUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__10CPlaneObj2PUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__8CBaseObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 48 B */
const struct __dw2_vte sym__vt_13CM2TexManager[6] __asm__("_vt$13CM2TexManager") = {
    { 0, 0, __tf13CM2TexManager }, { 0, 0, sym____13CM2TexManager },
    { 0, 0, Init__15CTextureManagerii }, { 0, 0, Clear__15CTextureManager },
    { 0, 0, AddTextureFromFTX__13CM2TexManagerPUI80 }, { 0, 0, AddTextureFromDIB__15CTextureManagerPCc }
};
#else
/* .rodata 48 B */
const u_int sym__vt_13CM2TexManager[12] __asm__("_vt$13CM2TexManager") = {
    0x00000000, (u_int)__tf13CM2TexManager, 0x00000000, (u_int)sym____13CM2TexManager,
    0x00000000, (u_int)Init__15CTextureManagerii, 0x00000000, (u_int)Clear__15CTextureManager,
    0x00000000, (u_int)AddTextureFromFTX__13CM2TexManagerPUI80, 0x00000000, (u_int)AddTextureFromDIB__15CTextureManagerPCc
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 88 B */
const struct __dw2_vte sym__vt_9CModelObj[11] __asm__("_vt$9CModelObj") = {
    { 0, 0, __tf9CModelObj }, { 0, 0, sym____9CModelObj },
    { 0, 0, Update__14CLightModelObj }, { 0, 0, AddChunkNormalPacket__9CModelObjPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__9CModelObjPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__14CLightModelObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }, { 0, 0, AddChunk__9CModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager },
    { 0, 0, SetBaseFrame__13CBaseModelObj }, { 0, 0, SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader },
    { 0, 0, SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader }
};
#else
/* .rodata 88 B */
const u_int sym__vt_9CModelObj[22] __asm__("_vt$9CModelObj") = {
    0x00000000, (u_int)__tf9CModelObj, 0x00000000, (u_int)sym____9CModelObj,
    0x00000000, (u_int)Update__14CLightModelObj, 0x00000000, (u_int)AddChunkNormalPacket__9CModelObjPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__9CModelObjPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__14CLightModelObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix, 0x00000000, (u_int)AddChunk__9CModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager,
    0x00000000, (u_int)SetBaseFrame__13CBaseModelObj, 0x00000000, (u_int)SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader,
    0x00000000, (u_int)SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 88 B */
const struct __dw2_vte sym__vt_14CLightModelObj[11] __asm__("_vt$14CLightModelObj") = {
    { 0, 0, __tf14CLightModelObj }, { 0, 0, sym____14CLightModelObj },
    { 0, 0, Update__14CLightModelObj }, { 0, 0, AddChunkNormalPacket__14CLightModelObjPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__14CLightModelObjPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__14CLightModelObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }, { 0, 0, AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager },
    { 0, 0, SetBaseFrame__13CBaseModelObj }, { 0, 0, SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader },
    { 0, 0, SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader }
};
#else
/* .rodata 88 B */
const u_int sym__vt_14CLightModelObj[22] __asm__("_vt$14CLightModelObj") = {
    0x00000000, (u_int)__tf14CLightModelObj, 0x00000000, (u_int)sym____14CLightModelObj,
    0x00000000, (u_int)Update__14CLightModelObj, 0x00000000, (u_int)AddChunkNormalPacket__14CLightModelObjPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__14CLightModelObjPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__14CLightModelObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix, 0x00000000, (u_int)AddChunk__14CLightModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager,
    0x00000000, (u_int)SetBaseFrame__13CBaseModelObj, 0x00000000, (u_int)SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader,
    0x00000000, (u_int)SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 88 B */
const struct __dw2_vte sym__vt_13CBaseModelObj[11] __asm__("_vt$13CBaseModelObj") = {
    { 0, 0, __tf13CBaseModelObj }, { 0, 0, sym____13CBaseModelObj },
    { 0, 0, Update__13CBaseModelObj }, { 0, 0, AddChunkNormalPacket__13CBaseModelObjPUiP15CTextureManager },
    { 0, 0, AddChunkAlphaPacket__13CBaseModelObjPUiP15CTextureManager }, { 0, 0, AddChunkShadowPacket__8CBaseObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }, { 0, 0, AddChunk__13CBaseModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager },
    { 0, 0, SetBaseFrame__13CBaseModelObj }, { 0, 0, SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader },
    { 0, 0, SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader }
};
#else
/* .rodata 88 B */
const u_int sym__vt_13CBaseModelObj[22] __asm__("_vt$13CBaseModelObj") = {
    0x00000000, (u_int)__tf13CBaseModelObj, 0x00000000, (u_int)sym____13CBaseModelObj,
    0x00000000, (u_int)Update__13CBaseModelObj, 0x00000000, (u_int)AddChunkNormalPacket__13CBaseModelObjPUiP15CTextureManager,
    0x00000000, (u_int)AddChunkAlphaPacket__13CBaseModelObjPUiP15CTextureManager, 0x00000000, (u_int)AddChunkShadowPacket__8CBaseObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix, 0x00000000, (u_int)AddChunk__13CBaseModelObjPUiPQ210CModelData9SPrimDataiP15CTextureManager,
    0x00000000, (u_int)SetBaseFrame__13CBaseModelObj, 0x00000000, (u_int)SetCurrentFrame__13CBaseModelObjPQ211CMotionData12SFrameHeader,
    0x00000000, (u_int)SetCurrentFrameNoCalc__13CBaseModelObjPQ211CMotionData12SFrameHeader
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 32 B */
const struct __dw2_vte sym__vt_13CFixModelObj2[4] __asm__("_vt$13CFixModelObj2") = {
    { 0, 0, __tf13CFixModelObj2 }, { 0, 0, sym____13CFixModelObj2 },
    { 0, 0, AddChunkNormalPacket__13CFixModelObj2PUiP15CTextureManager }, { 0, 0, AddChunkAlphaPacket__13CFixModelObj2PUiP15CTextureManager }
};
#else
/* .rodata 32 B */
const u_int sym__vt_13CFixModelObj2[8] __asm__("_vt$13CFixModelObj2") = {
    0x00000000, (u_int)__tf13CFixModelObj2, 0x00000000, (u_int)sym____13CFixModelObj2,
    0x00000000, (u_int)AddChunkNormalPacket__13CFixModelObj2PUiP15CTextureManager, 0x00000000, (u_int)AddChunkAlphaPacket__13CFixModelObj2PUiP15CTextureManager
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 32 B */
const struct __dw2_vte sym__vt_12CFixModelObj[4] __asm__("_vt$12CFixModelObj") = {
    { 0, 0, __tf12CFixModelObj }, { 0, 0, sym____12CFixModelObj },
    { 0, 0, AddChunkNormalPacket__12CFixModelObjPUiP15CTextureManager }, { 0, 0, AddChunkAlphaPacket__12CFixModelObjPUiP15CTextureManager }
};
#else
/* .rodata 32 B */
const u_int sym__vt_12CFixModelObj[8] __asm__("_vt$12CFixModelObj") = {
    0x00000000, (u_int)__tf12CFixModelObj, 0x00000000, (u_int)sym____12CFixModelObj,
    0x00000000, (u_int)AddChunkNormalPacket__12CFixModelObjPUiP15CTextureManager, 0x00000000, (u_int)AddChunkAlphaPacket__12CFixModelObjPUiP15CTextureManager
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* .rodata 56 B */
const struct __dw2_vte sym__vt_8CBaseObj[7] __asm__("_vt$8CBaseObj") = {
    { 0, 0, __tf8CBaseObj }, { 0, 0, sym____8CBaseObj },
    { 0, 0, __pure_virtual }, { 0, 0, __pure_virtual },
    { 0, 0, __pure_virtual }, { 0, 0, AddChunkShadowPacket__8CBaseObjPUiPA3_f },
    { 0, 0, ClipTest__8CBaseObjR7CMatrix }
};
#else
/* .rodata 56 B */
const u_int sym__vt_8CBaseObj[14] __asm__("_vt$8CBaseObj") = {
    0x00000000, (u_int)__tf8CBaseObj, 0x00000000, (u_int)sym____8CBaseObj,
    0x00000000, (u_int)__pure_virtual, 0x00000000, (u_int)__pure_virtual,
    0x00000000, (u_int)__pure_virtual, 0x00000000, (u_int)AddChunkShadowPacket__8CBaseObjPUiPA3_f,
    0x00000000, (u_int)ClipTest__8CBaseObjR7CMatrix
};
#endif
/* .sbss 4 B, size from next symbol */
static u_char sym__16_GLOBAL__N_g_pad_g_fDelta[4] __asm__("_16_GLOBAL_$N$g_pad$g_fDelta");
/* .bss 32 B, size from next symbol */
static u_char vOldLegPosition[32];
#if DW2_REGION == DW2_REGION_FR
/* 0x3dec90 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dec90[] = "10CSdfReader";
/* 0x3deca0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deca0[] = "7CCamera";
/* 0x3decc0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3decc0[] = "10CSdfReader";
/* 0x3decd0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3decd0[] = "7CCamera";
/* 0x3decf0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3decf0[] = "10CSdfReader";
/* 0x3ded00 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ded00[] = "7CCamera";
/* 0x3ded78 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ded78[] = "10CSdfReader";
/* 0x3ded88 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ded88[] = "7CCamera";
/* 0x3df610 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df610[] = "17CEulerInteraction";
/* 0x3df638 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df638[] = "16CCollisionObject";
/* 0x3df650 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df650[] = "10CSdfReader";
/* 0x3df660 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df660[] = "7CCamera";
/* 0x3df670 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df670[] = "bad_alloc";
/* 0x3df720 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df720[] = "17CEulerInteraction";
/* 0x3df748 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df748[] = "16CCollisionObject";
/* 0x3df760 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df760[] = "10CSdfReader";
/* 0x3df770 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df770[] = "7CCamera";
/* 0x3df780 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df780[] = "bad_alloc";
/* 0x3df8a0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df8a0[] = "17CEulerInteraction";
/* 0x3df8c8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df8c8[] = "16CCollisionObject";
/* 0x3df8e0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df8e0[] = "10CSdfReader";
/* 0x3df8f0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df8f0[] = "7CCamera";
/* 0x3df900 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df900[] = "bad_alloc";
/* 0x3dfab0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfab0[] = "17CEulerInteraction";
/* 0x3dfad8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfad8[] = "16CCollisionObject";
/* 0x3dfaf0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfaf0[] = "10CSdfReader";
/* 0x3dfb00 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfb00[] = "7CCamera";
/* 0x3dfb10 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfb10[] = "bad_alloc";
/* 0x3dfbc8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfbc8[] = "17CEulerInteraction";
/* 0x3dfbf0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfbf0[] = "16CCollisionObject";
/* 0x3dfc08 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfc08[] = "10CSdfReader";
/* 0x3dfc18 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfc18[] = "7CCamera";
/* 0x3dfc28 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfc28[] = "bad_alloc";
/* 0x3dfce0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfce0[] = "17CEulerInteraction";
/* 0x3dfd08 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfd08[] = "16CCollisionObject";
/* 0x3dfd20 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfd20[] = "10CSdfReader";
/* 0x3dfd30 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfd30[] = "7CCamera";
/* 0x3dfd40 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfd40[] = "bad_alloc";
/* 0x3dfe28 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe28[] = "17CEulerInteraction";
/* 0x3dfe50 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe50[] = "16CCollisionObject";
/* 0x3dfe68 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe68[] = "10CSdfReader";
/* 0x3dfe78 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe78[] = "7CCamera";
/* 0x3dfe90 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe90[] = "bad_alloc";
/* 0x3e0018 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0018[] = "17CEulerInteraction";
/* 0x3e0040 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0040[] = "16CCollisionObject";
/* 0x3e0058 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0058[] = "10CSdfReader";
/* 0x3e0068 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0068[] = "7CCamera";
/* 0x3e0080 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0080[] = "bad_alloc";
/* 0x3e01a0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e01a0[] = "17CEulerInteraction";
/* 0x3e01c8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e01c8[] = "16CCollisionObject";
/* 0x3e01e0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e01e0[] = "10CSdfReader";
/* 0x3e01f0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e01f0[] = "7CCamera";
/* 0x3e0200 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0200[] = "bad_alloc";
/* 0x3e2208 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2208[] = "bad_alloc";
/* 0x3e2280 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2280[] = "16CCollisionObject";
/* 0x3e22e0 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e22e0[] = "11CPlaneData2";
/* 0x3e2330 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2330[] = "10CSdfReader";
/* 0x3e2340 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2340[] = "7CCamera";
/* 0x3e2350 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2350[] = "bad_alloc";
/* 0x3e2370 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2370[] = "10CSdfReader";
/* 0x3e2380 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2380[] = "7CCamera";
/* 0x3e2710 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2710[] = "Q22FU5CFile";
#elif DW2_REGION == DW2_REGION_DE
/* 0x3deac0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deac0[] = "10CSdfReader";
/* 0x3dead0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dead0[] = "7CCamera";
/* 0x3deaf0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deaf0[] = "10CSdfReader";
/* 0x3deb00 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deb00[] = "7CCamera";
/* 0x3deb20 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deb20[] = "10CSdfReader";
/* 0x3deb30 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deb30[] = "7CCamera";
/* 0x3deba8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3deba8[] = "10CSdfReader";
/* 0x3debb8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3debb8[] = "7CCamera";
/* 0x3df440 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df440[] = "17CEulerInteraction";
/* 0x3df468 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df468[] = "16CCollisionObject";
/* 0x3df480 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df480[] = "10CSdfReader";
/* 0x3df490 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df490[] = "7CCamera";
/* 0x3df4a0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df4a0[] = "bad_alloc";
/* 0x3df550 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df550[] = "17CEulerInteraction";
/* 0x3df578 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df578[] = "16CCollisionObject";
/* 0x3df590 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df590[] = "10CSdfReader";
/* 0x3df5a0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df5a0[] = "7CCamera";
/* 0x3df5b0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df5b0[] = "bad_alloc";
/* 0x3df6d0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df6d0[] = "17CEulerInteraction";
/* 0x3df6f8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df6f8[] = "16CCollisionObject";
/* 0x3df710 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df710[] = "10CSdfReader";
/* 0x3df720 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df720[] = "7CCamera";
/* 0x3df730 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df730[] = "bad_alloc";
/* 0x3df8e0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df8e0[] = "17CEulerInteraction";
/* 0x3df908 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df908[] = "16CCollisionObject";
/* 0x3df920 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df920[] = "10CSdfReader";
/* 0x3df930 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df930[] = "7CCamera";
/* 0x3df940 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df940[] = "bad_alloc";
/* 0x3df9f8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3df9f8[] = "17CEulerInteraction";
/* 0x3dfa20 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfa20[] = "16CCollisionObject";
/* 0x3dfa38 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfa38[] = "10CSdfReader";
/* 0x3dfa48 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfa48[] = "7CCamera";
/* 0x3dfa58 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfa58[] = "bad_alloc";
/* 0x3dfb10 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfb10[] = "17CEulerInteraction";
/* 0x3dfb38 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfb38[] = "16CCollisionObject";
/* 0x3dfb50 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfb50[] = "10CSdfReader";
/* 0x3dfb60 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfb60[] = "7CCamera";
/* 0x3dfb70 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfb70[] = "bad_alloc";
/* 0x3dfc58 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfc58[] = "17CEulerInteraction";
/* 0x3dfc80 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfc80[] = "16CCollisionObject";
/* 0x3dfc98 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfc98[] = "10CSdfReader";
/* 0x3dfca8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfca8[] = "7CCamera";
/* 0x3dfcc0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfcc0[] = "bad_alloc";
/* 0x3dfe48 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe48[] = "17CEulerInteraction";
/* 0x3dfe70 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe70[] = "16CCollisionObject";
/* 0x3dfe88 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe88[] = "10CSdfReader";
/* 0x3dfe98 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfe98[] = "7CCamera";
/* 0x3dfeb0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfeb0[] = "bad_alloc";
/* 0x3dffd0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dffd0[] = "17CEulerInteraction";
/* 0x3dfff8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dfff8[] = "16CCollisionObject";
/* 0x3e0010 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0010[] = "10CSdfReader";
/* 0x3e0020 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0020[] = "7CCamera";
/* 0x3e0030 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0030[] = "bad_alloc";
/* 0x3e2038 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2038[] = "bad_alloc";
/* 0x3e20b0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e20b0[] = "16CCollisionObject";
/* 0x3e2110 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2110[] = "11CPlaneData2";
/* 0x3e2160 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2160[] = "10CSdfReader";
/* 0x3e2170 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2170[] = "7CCamera";
/* 0x3e2180 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2180[] = "bad_alloc";
/* 0x3e21a0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e21a0[] = "10CSdfReader";
/* 0x3e21b0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e21b0[] = "7CCamera";
/* 0x3e2540 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e2540[] = "Q22FU5CFile";
#elif DW2_REGION >= DW2_REGION_EU
/* 0x3dd4d0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd4d0[] = "10CSdfReader";
/* 0x3dd4e0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd4e0[] = "7CCamera";
/* 0x3dd500 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd500[] = "10CSdfReader";
/* 0x3dd510 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd510[] = "7CCamera";
/* 0x3dd530 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd530[] = "10CSdfReader";
/* 0x3dd540 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd540[] = "7CCamera";
/* 0x3dd5b8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd5b8[] = "10CSdfReader";
/* 0x3dd5c8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd5c8[] = "7CCamera";
/* 0x3dde50 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dde50[] = "17CEulerInteraction";
/* 0x3dde78 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dde78[] = "16CCollisionObject";
/* 0x3dde90 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dde90[] = "10CSdfReader";
/* 0x3ddea0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddea0[] = "7CCamera";
/* 0x3ddeb0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddeb0[] = "bad_alloc";
/* 0x3ddf60 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddf60[] = "17CEulerInteraction";
/* 0x3ddf88 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddf88[] = "16CCollisionObject";
/* 0x3ddfa0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddfa0[] = "10CSdfReader";
/* 0x3ddfb0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddfb0[] = "7CCamera";
/* 0x3ddfc0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3ddfc0[] = "bad_alloc";
/* 0x3de0e0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de0e0[] = "17CEulerInteraction";
/* 0x3de108 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de108[] = "16CCollisionObject";
/* 0x3de120 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de120[] = "10CSdfReader";
/* 0x3de130 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de130[] = "7CCamera";
/* 0x3de140 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de140[] = "bad_alloc";
/* 0x3de2f0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de2f0[] = "17CEulerInteraction";
/* 0x3de318 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de318[] = "16CCollisionObject";
/* 0x3de330 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de330[] = "10CSdfReader";
/* 0x3de340 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de340[] = "7CCamera";
/* 0x3de350 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de350[] = "bad_alloc";
/* 0x3de408 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de408[] = "17CEulerInteraction";
/* 0x3de430 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de430[] = "16CCollisionObject";
/* 0x3de448 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de448[] = "10CSdfReader";
/* 0x3de458 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de458[] = "7CCamera";
/* 0x3de468 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de468[] = "bad_alloc";
/* 0x3de520 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de520[] = "17CEulerInteraction";
/* 0x3de548 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de548[] = "16CCollisionObject";
/* 0x3de560 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de560[] = "10CSdfReader";
/* 0x3de570 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de570[] = "7CCamera";
/* 0x3de580 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de580[] = "bad_alloc";
/* 0x3de668 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de668[] = "17CEulerInteraction";
/* 0x3de690 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de690[] = "16CCollisionObject";
/* 0x3de6a8 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de6a8[] = "10CSdfReader";
/* 0x3de6b8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de6b8[] = "7CCamera";
/* 0x3de6d0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de6d0[] = "bad_alloc";
/* 0x3de858 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de858[] = "17CEulerInteraction";
/* 0x3de880 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de880[] = "16CCollisionObject";
/* 0x3de898 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de898[] = "10CSdfReader";
/* 0x3de8a8 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de8a8[] = "7CCamera";
/* 0x3de8c0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de8c0[] = "bad_alloc";
/* 0x3de9e0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3de9e0[] = "17CEulerInteraction";
/* 0x3dea08 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dea08[] = "16CCollisionObject";
/* 0x3dea20 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dea20[] = "10CSdfReader";
/* 0x3dea30 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dea30[] = "7CCamera";
/* 0x3dea40 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dea40[] = "bad_alloc";
/* 0x3e0a48 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0a48[] = "bad_alloc";
/* 0x3e0ac0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0ac0[] = "16CCollisionObject";
/* 0x3e0b20 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0b20[] = "11CPlaneData2";
/* 0x3e0b70 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0b70[] = "10CSdfReader";
/* 0x3e0b80 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0b80[] = "7CCamera";
/* 0x3e0b90 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0b90[] = "bad_alloc";
/* 0x3e0bb0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0bb0[] = "10CSdfReader";
/* 0x3e0bc0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0bc0[] = "7CCamera";
/* 0x3e0f50 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3e0f50[] = "Q22FU5CFile";
#elif DW2_REGION >= DW2_REGION_US
/* 0x3d9b90 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9b90[] = "10CSdfReader";
/* 0x3d9ba0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9ba0[] = "7CCamera";
/* 0x3d9bc0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9bc0[] = "10CSdfReader";
/* 0x3d9bd0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9bd0[] = "7CCamera";
/* 0x3d9bf0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9bf0[] = "10CSdfReader";
/* 0x3d9c00 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9c00[] = "7CCamera";
/* 0x3d9c78 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9c78[] = "10CSdfReader";
/* 0x3d9c88 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3d9c88[] = "7CCamera";
/* 0x3da510 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da510[] = "17CEulerInteraction";
/* 0x3da538 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da538[] = "16CCollisionObject";
/* 0x3da550 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da550[] = "10CSdfReader";
/* 0x3da560 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da560[] = "7CCamera";
/* 0x3da570 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da570[] = "bad_alloc";
/* 0x3da620 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da620[] = "17CEulerInteraction";
/* 0x3da648 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da648[] = "16CCollisionObject";
/* 0x3da660 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da660[] = "10CSdfReader";
/* 0x3da670 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da670[] = "7CCamera";
/* 0x3da680 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da680[] = "bad_alloc";
/* 0x3da7a0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da7a0[] = "17CEulerInteraction";
/* 0x3da7c8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da7c8[] = "16CCollisionObject";
/* 0x3da7e0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da7e0[] = "10CSdfReader";
/* 0x3da7f0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da7f0[] = "7CCamera";
/* 0x3da800 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da800[] = "bad_alloc";
/* 0x3da9b0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da9b0[] = "17CEulerInteraction";
/* 0x3da9d8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da9d8[] = "16CCollisionObject";
/* 0x3da9f0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3da9f0[] = "10CSdfReader";
/* 0x3daa00 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daa00[] = "7CCamera";
/* 0x3daa10 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daa10[] = "bad_alloc";
/* 0x3daac8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daac8[] = "17CEulerInteraction";
/* 0x3daaf0 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daaf0[] = "16CCollisionObject";
/* 0x3dab08 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dab08[] = "10CSdfReader";
/* 0x3dab18 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dab18[] = "7CCamera";
/* 0x3dab28 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dab28[] = "bad_alloc";
/* 0x3dabe0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dabe0[] = "17CEulerInteraction";
/* 0x3dac08 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dac08[] = "16CCollisionObject";
/* 0x3dac20 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dac20[] = "10CSdfReader";
/* 0x3dac30 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dac30[] = "7CCamera";
/* 0x3dac40 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dac40[] = "bad_alloc";
/* 0x3dad28 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dad28[] = "17CEulerInteraction";
/* 0x3dad50 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dad50[] = "16CCollisionObject";
/* 0x3dad68 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dad68[] = "10CSdfReader";
/* 0x3dad78 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dad78[] = "7CCamera";
/* 0x3dad90 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dad90[] = "bad_alloc";
/* 0x3daf18 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daf18[] = "17CEulerInteraction";
/* 0x3daf40 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daf40[] = "16CCollisionObject";
/* 0x3daf58 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daf58[] = "10CSdfReader";
/* 0x3daf68 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daf68[] = "7CCamera";
/* 0x3daf80 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3daf80[] = "bad_alloc";
/* 0x3db0a0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3db0a0[] = "17CEulerInteraction";
/* 0x3db0c8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3db0c8[] = "16CCollisionObject";
/* 0x3db0e0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3db0e0[] = "10CSdfReader";
/* 0x3db0f0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3db0f0[] = "7CCamera";
/* 0x3db100 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3db100[] = "bad_alloc";
/* 0x3dd108 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd108[] = "bad_alloc";
/* 0x3dd180 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd180[] = "16CCollisionObject";
/* 0x3dd1e0 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd1e0[] = "11CPlaneData2";
/* 0x3dd230 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd230[] = "10CSdfReader";
/* 0x3dd240 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd240[] = "7CCamera";
/* 0x3dd250 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd250[] = "bad_alloc";
/* 0x3dd270 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd270[] = "10CSdfReader";
/* 0x3dd280 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd280[] = "7CCamera";
/* 0x3dd610 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3dd610[] = "Q22FU5CFile";
#else
/* 0x3b36a0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b36a0[] = "10CSdfReader";
/* 0x3b36b0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b36b0[] = "7CCamera";
/* 0x3b36d0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b36d0[] = "10CSdfReader";
/* 0x3b36e0 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b36e0[] = "7CCamera";
/* 0x3b3700 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3700[] = "10CSdfReader";
/* 0x3b3710 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3710[] = "7CCamera";
/* 0x3b3788 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3788[] = "10CSdfReader";
/* 0x3b3798 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b3798[] = "7CCamera";
/* 0x3b4020 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4020[] = "17CEulerInteraction";
/* 0x3b4048 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4048[] = "16CCollisionObject";
/* 0x3b4060 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4060[] = "10CSdfReader";
/* 0x3b4070 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4070[] = "7CCamera";
/* 0x3b4080 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4080[] = "bad_alloc";
/* 0x3b4130 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4130[] = "17CEulerInteraction";
/* 0x3b4158 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4158[] = "16CCollisionObject";
/* 0x3b4170 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4170[] = "10CSdfReader";
/* 0x3b4180 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4180[] = "7CCamera";
/* 0x3b4190 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4190[] = "bad_alloc";
/* 0x3b42b0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b42b0[] = "17CEulerInteraction";
/* 0x3b42d8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b42d8[] = "16CCollisionObject";
/* 0x3b42f0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b42f0[] = "10CSdfReader";
/* 0x3b4300 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4300[] = "7CCamera";
/* 0x3b4310 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4310[] = "bad_alloc";
/* 0x3b44c0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b44c0[] = "17CEulerInteraction";
/* 0x3b44e8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b44e8[] = "16CCollisionObject";
/* 0x3b4500 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4500[] = "10CSdfReader";
/* 0x3b4510 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4510[] = "7CCamera";
/* 0x3b4520 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4520[] = "bad_alloc";
/* 0x3b45d8 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b45d8[] = "17CEulerInteraction";
/* 0x3b4600 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4600[] = "16CCollisionObject";
/* 0x3b4618 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4618[] = "10CSdfReader";
/* 0x3b4628 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4628[] = "7CCamera";
/* 0x3b4638 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4638[] = "bad_alloc";
/* 0x3b46f0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b46f0[] = "17CEulerInteraction";
/* 0x3b4718 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4718[] = "16CCollisionObject";
/* 0x3b4730 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4730[] = "10CSdfReader";
/* 0x3b4740 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4740[] = "7CCamera";
/* 0x3b4750 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4750[] = "bad_alloc";
/* 0x3b4838 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4838[] = "17CEulerInteraction";
/* 0x3b4860 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4860[] = "16CCollisionObject";
/* 0x3b4878 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4878[] = "10CSdfReader";
/* 0x3b4888 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4888[] = "7CCamera";
/* 0x3b48a0 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b48a0[] = "bad_alloc";
/* 0x3b4a28 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4a28[] = "17CEulerInteraction";
/* 0x3b4a50 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4a50[] = "16CCollisionObject";
/* 0x3b4a68 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4a68[] = "10CSdfReader";
/* 0x3b4a78 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4a78[] = "7CCamera";
/* 0x3b4a90 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4a90[] = "bad_alloc";
/* 0x3b4bb0 .rodata 20 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4bb0[] = "17CEulerInteraction";
/* 0x3b4bd8 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4bd8[] = "16CCollisionObject";
/* 0x3b4bf0 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4bf0[] = "10CSdfReader";
/* 0x3b4c00 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4c00[] = "7CCamera";
/* 0x3b4c10 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b4c10[] = "bad_alloc";
/* 0x3b6c18 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6c18[] = "bad_alloc";
/* 0x3b6c90 .rodata 19 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6c90[] = "16CCollisionObject";
/* 0x3b6cf0 .rodata 14 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6cf0[] = "11CPlaneData2";
/* 0x3b6d40 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6d40[] = "10CSdfReader";
/* 0x3b6d50 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6d50[] = "7CCamera";
/* 0x3b6d60 .rodata 10 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6d60[] = "bad_alloc";
/* 0x3b6d80 .rodata 13 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6d80[] = "10CSdfReader";
/* 0x3b6d90 .rodata 9 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b6d90[] = "7CCamera";
/* 0x3b7120 .rodata 12 B: unnamed and referenced by no code (an unused literal the compiler emitted); defined here, bound to its address by _data.unit.json */
const char anon_3b7120[] = "Q22FU5CFile";
#endif
