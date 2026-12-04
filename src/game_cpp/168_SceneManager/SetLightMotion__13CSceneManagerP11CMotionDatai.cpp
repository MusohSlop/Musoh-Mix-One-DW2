#include "168_SceneManager.h"

/* FAKEMATCH: point-light row stores as int byte offsets plus the manager (instead of the header's
   SetPoint).  Each offset is its own statement so fold cannot move the constant onto the manager;
   combine then reassociates (index*16 + k) + lm into (index*16 + lm) + k, which gives the original
   index-first addu and keeps three adds for reload_cse to turn into the original copies. */
static inline void SetPointRow(CLightManager *lm, int index, float x, float y, float z)
{
    int ox = index * 16 + 48;
    int oy = index * 16 + 52;
    int oz = index * 16 + 56;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    float *px = (float *)(ox + (__INTPTR_TYPE__)lm);
#else
    float *px = (float *)(ox + (int)lm);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    float *py = (float *)(oy + (__INTPTR_TYPE__)lm);
#else
    float *py = (float *)(oy + (int)lm);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    float *pz = (float *)(oz + (__INTPTR_TYPE__)lm);
#else
    float *pz = (float *)(oz + (int)lm);
#endif
    *px = x;
    *py = y;
    *pz = z;
}

void CSceneManager::SetLightMotion(CMotionData *motion, int index)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    /* PC (64-bit): the frame word converts to its pointer first (include/168_SceneManager.h) */
    SLightFrame *frame = (SLightFrame *)(void *)motion->m_pHeader->frames[index];
#else
    SLightFrame *frame = (SLightFrame *)motion->m_pHeader->frames[index];
#endif
    SParallelKey *key = frame->keys.parallel;
    CMatrix matrix;
    unsigned int i;

    matrix.RotateX(g_fPI);
    if (key->key.type == 4) {
        SetParallelLight();
        for (i = 0; i < frame->count; i++, key++) {
            CVector direction(-key->key.vector[0], -key->key.vector[1], -key->key.vector[2]);
            direction *= matrix;
            m_pLightManager->SetParallel(key->key.light, direction.x, direction.y, direction.z);
            m_pLightManager->SetColor(key->key.light, key->key.color[0], key->key.color[1], key->key.color[2]);
        }
    } else {
        SPointKey *point = (SPointKey *)key;
        SetPointLight();
        for (i = 0; i < frame->count; i++, point++) {
            CVector position(point->key.vector[0], point->key.vector[1], point->key.vector[2]);
            position *= matrix;
            SetPointRow(m_pLightManager, point->key.light, position.x, position.y, position.z);
            m_pLightManager->SetColor(point->key.light, point->key.color[0], point->key.color[1], point->key.color[2]);
        }
    }
}
