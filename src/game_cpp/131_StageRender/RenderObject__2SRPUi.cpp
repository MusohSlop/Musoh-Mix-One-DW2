/* StageRender.cpp: SR::RenderObject(unsigned int *) - DMA chain for the stage objects [6..n)
   drawn with the fixed VU1 engine; n depends on the stage. */
#include "131_StageRender.h"

extern "C" U *RenderObject__2SRPUi(U *p)
{
    CFixModelObj **arr;
    float fnear, ffar;
    int n;

    if (g_nStageID == -1 || !g_bVisible)
        return p;
    arr = _10CBaseScene$m_stageArray.m_data;
    int start = 6;
    switch (g_nStageID) {
    case 55: n = 39; break;
    case 56: n = 12; break;
    case 58: n = 25; break;
    case 60: n = 17; break;
    case 59: n = 19; break;
    case 61: n = 16; break;
    default: return p;
    }
    p = SetupFogColor__2PUPUiUcUcUc(p, g_fogColor.r, g_fogColor.g, g_fogColor.b);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on()) {
        /* PC: the same chain as scene jobs (dw2_native.h); the GS register writes stay in the packet */
        p = dw2_scene_engine(p, DW2_FIX_ENGINE, 0);
        p = dw2_scene_depth(p, _13CSceneManager$m_pCamera->m_near, _13CSceneManager$m_pCamera->m_far);
        for (int i = start; i < n; i++) {
            CFixModelObj *obj = arr[i];
            SR_MODEL_PC(p, obj)
            p = DisableAlphaBlend__2PUPUi(p);
            p = obj->Render(p, _13CSceneManager$m_pTexManager);
            p = EnableAlphaBlend__2PUPUi(p);
            p = obj->RenderAlpha(p, _13CSceneManager$m_pTexManager);
        }
        return p;
    }
    return p;   /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
    p = Engine(p, FixEngine, 0x50000001);
    ffar = _13CSceneManager$m_pCamera->m_far;
    fnear = _13CSceneManager$m_pCamera->m_near;
    *p++ = 0x6c010013;
    *p++ = 0;
    *p++ = 0;
    *p++ = *(U *)&fnear;
    *p++ = *(U *)&ffar;
    *p++ = 0;
    for (int i = start; i < n; i++) {
        CFixModelObj *obj = arr[i];
        SR_MODEL(p, obj, 0x10000000)
        p = DisableAlphaBlend__2PUPUi(p);
        p = obj->Render(p, _13CSceneManager$m_pTexManager);
        p = EnableAlphaBlend__2PUPUi(p);
        p = obj->RenderAlpha(p, _13CSceneManager$m_pTexManager);
    }
    return p;
#endif
}
