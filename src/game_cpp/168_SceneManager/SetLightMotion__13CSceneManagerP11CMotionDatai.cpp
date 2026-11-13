#include "168_SceneManager.h"

void CSceneManager::SetLightMotion(CMotionData *motion, int index)
{
    SLightFrame *frame = (SLightFrame *)motion->m_pHeader->frames[index];
    SParallelKey *key = frame->keys.parallel;
    CLightManager *light;
    CMatrix matrix;
    unsigned int i;

    matrix.RotateX(g_fPI);
    if (key->key.type == 4) {
        SetParallelLight();
        for (i = 0; i < frame->count; i++, key++) {
            CVector direction(-key->key.vector[0], -key->key.vector[1], -key->key.vector[2]);
            direction *= matrix;
            light = m_pLightManager;
            light->SetParallel(key->key.light, direction);
            light->SetColor(key->key.light, key->key.color);
        }
    } else {
        SPointKey *point = (SPointKey *)key;
        SetPointLight();
        for (i = 0; i < frame->count; i++, point++) {
            CVector position(point->key.vector[0], point->key.vector[1], point->key.vector[2]);
            position *= matrix;
            light = m_pLightManager;
            light->SetPoint(point->key.light, position);
            light->SetColor(point->key.light, point->key.color);
        }
    }
}
