#include "168_SceneManager.h"

void CSceneManager::SetLightMotion(CMotionData *motion, int index)
{
    SLightFrame *frame = (SLightFrame *)motion->m_pHeader->frames[index];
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
            m_pLightManager->SetPoint(point->key.light, position.x, position.y, position.z);
            m_pLightManager->SetColor(point->key.light, point->key.color[0], point->key.color[1], point->key.color[2]);
        }
    }
}
