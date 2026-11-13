/* StageRender.cpp: SR::RenderStage(unsigned int *) - DMA chain for the stage ground models
   (no-light engine for the sea/sky parts [2..5], fixed engine for the land [0] and [1]).
   The camera near/far words are read as floats and moved to integer registers one at a time
   (lwc1/mfc1, f0 reused): each bit copy is taken before the next load. */
#include "131_StageRender.h"

extern "C" U *RenderStage__2SRPUi(U *p)
{
    CFixModelObj **arr;
    CFixModelObj *obj;
    float fnear, ffar;

    if (g_nStageID == -1 || !g_bVisible)
        return p;
    arr = _10CBaseScene$m_stageArray;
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
    p = SetupFogColor__2PUPUiUcUcUc(p, g_fogColor[0], g_fogColor[1], g_fogColor[2]);
    p = Engine(p, FixEngine, 0x50000001);
    fnear = _13CSceneManager$m_pCamera->m_near;
    *p++ = 0x10000000;
    U near_bits = *(U *)&fnear;
    ffar = _13CSceneManager$m_pCamera->m_far;
    *p++ = 0x6c010013;
    U far_bits = *(U *)&ffar;
    *p++ = 0;
    *p++ = 0;
    *p++ = near_bits;
    *p++ = far_bits;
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
}
