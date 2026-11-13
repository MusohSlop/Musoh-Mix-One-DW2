#include "168_SceneManager.h"

int CSceneManager::CreateFromSDF(UI80 *data)
{
    m_pSceneReader->SetAlias(data);
    return CreateFromSdfReader();
}
