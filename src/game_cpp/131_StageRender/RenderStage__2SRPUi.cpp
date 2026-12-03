/* StageRender.cpp: SR::RenderStage(unsigned int *) - DMA chain for the stage ground models
   (no-light engine for the sea/sky parts [2..5], fixed engine for the land [0] and [1]).
   The camera near/far words are float locals stored as their bit patterns (lwc1/mfc1). */
#include "131_StageRender.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC, the scenes drawn natively: the same chain as scene jobs (dw2_native.h) in place of the engines' DMA calls, the
   uploads and the MSCALs; the GS register writes stay in the packet */
static U *RenderStagePC(U *p)
{
    CFixModelObj **arr = _10CBaseScene$m_stageArray.m_data;
    CFixModelObj *obj;
    if (arr[2]->m_bVisible) {
        p = dw2_scene_engine(p, DW2_NO_LIGHT_ENGINE, 0);
        p = DisableAlphaBlend__2PUPUi(p);
        for (int i = 2; i < 6; i++) {
            CFixModelObj *o = arr[i];
            SR_MODEL_PC(p, o)
            p = o->Render(p, _13CSceneManager$m_pTexManager);
        }
    }
    p = SetupFogColor__2PUPUiUcUcUc(p, g_fogColor.r, g_fogColor.g, g_fogColor.b);
    p = dw2_scene_engine(p, DW2_FIX_ENGINE, 0);
    p = dw2_scene_depth(p, _13CSceneManager$m_pCamera->m_near, _13CSceneManager$m_pCamera->m_far);
    obj = arr[0];
    SR_MODEL_PC(p, obj)
    p = DisableAlphaBlend__2PUPUi(p);
    p = obj->Render(p, _13CSceneManager$m_pTexManager);
    p = EnableAlphaBlend__2PUPUi(p);
    p = obj->RenderAlpha(p, _13CSceneManager$m_pTexManager);
    obj = arr[1];
    if (obj->m_bVisible) {
        if (obj->m_bChunk) {
            p = AddChunkNormalPacket__2CSPUiP12CFixModelObj(p, obj);
        } else {
            SR_MODEL_PC(p, obj)
            p = DisableAlphaBlend__2PUPUi(p);
            p = obj->Render(p, _13CSceneManager$m_pTexManager);
            p = EnableAlphaBlend__2PUPUi(p);
            p = obj->RenderAlpha(p, _13CSceneManager$m_pTexManager);
        }
    }
    return p;
}
#endif

extern "C" U *RenderStage__2SRPUi(U *p)
{
    CFixModelObj **arr;
    CFixModelObj *obj;
    float fnear, ffar;

    if (g_nStageID == -1 || !g_bVisible)
        return p;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on())
        return RenderStagePC(p);
    return p;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
    arr = _10CBaseScene$m_stageArray.m_data;
    if (arr[2]->m_bVisible) {
        p = Engine(p, NoLightEngine, 0x50000000);
        *p++ = 0x10000000;
        *p++ = 0;
        p = DisableAlphaBlend__2PUPUi(p);
        for (int i = 2; i < 6; i++) {
            CFixModelObj *o = arr[i];
            SR_MODEL(p, o, 0x11000000)
            p = o->Render(p, _13CSceneManager$m_pTexManager);
        }
    }
    p = SetupFogColor__2PUPUiUcUcUc(p, g_fogColor.r, g_fogColor.g, g_fogColor.b);
    p = Engine(p, FixEngine, 0x50000001);
    ffar = _13CSceneManager$m_pCamera->m_far;
    fnear = _13CSceneManager$m_pCamera->m_near;
    *p++ = 0x10000000;
    *p++ = 0x6c010013;
    *p++ = 0;
    *p++ = 0;
    *p++ = *(U *)&fnear;
    *p++ = *(U *)&ffar;
    obj = arr[0];
    SR_MODEL(p, obj, 0)
    p = DisableAlphaBlend__2PUPUi(p);
    p = obj->Render(p, _13CSceneManager$m_pTexManager);
    p = EnableAlphaBlend__2PUPUi(p);
    p = obj->RenderAlpha(p, _13CSceneManager$m_pTexManager);
    obj = arr[1];
    if (obj->m_bVisible) {
        if (obj->m_bChunk) {
            p = AddChunkNormalPacket__2CSPUiP12CFixModelObj(p, obj);
        } else {
            SR_MODEL(p, obj, 0)
            p = DisableAlphaBlend__2PUPUi(p);
            p = obj->Render(p, _13CSceneManager$m_pTexManager);
            p = EnableAlphaBlend__2PUPUi(p);
            p = obj->RenderAlpha(p, _13CSceneManager$m_pTexManager);
        }
    }
    return p;
#endif
}
