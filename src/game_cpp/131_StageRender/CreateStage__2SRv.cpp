/* StageRender.cpp: SR::CreateStage() - allocates the stage models (enough for the largest
   stage; [2..5] are CFixModelObj2), orients the sea/sky parts and sets up the water plane.
   The file-static objects with constructors are defined here too (SR_DEFINE_OBJECTS), so this
   source also produces the static initializer _GLOBAL_$I$CreateStage__2SRv (named after this
   first public function). */
#define SR_DEFINE_OBJECTS
#include "131_StageRender.h"

/* CM2TexManager::GetEffectTexNum, using this TU's existing layout view. */
static inline int GetEffectTexNum(const CTextureManager *manager)
{
    return manager->m_baseTexture;
}

extern "C" void CreateStage__2SRv()
{
    CPtrArray<CFixModelObj, 4096> &stage = _10CBaseScene$m_stageArray;
    int count[6] = { 39, 12, 25, 17, 19, 16 };
    int max = 0;

    for (int i = 0; i < 6; i++)
        if (max < count[i])
            max = count[i];
    for (int i = 0; i < max; i++) {
        CFixModelObj *obj;
        if (i >= 2 && i < 6)
            obj = new CFixModelObj2;
        else
            obj = new CFixModelObj;
        stage.Add(obj);
    }

    CFixModelObj *obj = stage[2];
    obj->m_pModel = _13CSceneManager$m_modelArray[62];
    obj->m_matrix.Unit();
    float pi = g_fPI;
    float tilt = pi / 6.0f;
    obj->m_matrix.RotateY(tilt);
    obj->m_matrix.RotateX(pi);

    obj = stage[3];
    obj->m_pModel = _13CSceneManager$m_modelArray[62];
    obj->m_matrix.Unit();
    obj->m_matrix.RotateY(pi);
    obj->m_matrix.RotateY(tilt);
    obj->m_matrix.RotateX(pi);

    obj = stage[4];
    obj->m_pModel = _13CSceneManager$m_modelArray[62];
    obj->m_matrix.Unit();
    obj->m_matrix.RotateY(pi * 0.5f);
    obj->m_matrix.RotateY(tilt);
    obj->m_matrix.RotateX(pi);

    obj = stage[5];
    obj->m_pModel = _13CSceneManager$m_modelArray[62];
    obj->m_matrix.Unit();
    obj->m_matrix.RotateY(-pi * 0.5f);
    obj->m_matrix.RotateY(tilt);
    obj->m_matrix.RotateX(pi);

    g_planeData.SetRowColumn(32, 32, 6000.0f, 6000.0f);
    g_planeObj.GetMatrix().Unit();
    g_planeObj.RotateX(-pi * 0.5f);
    g_planeObj.SetTexture(GetEffectTexNum(_13CSceneManager$m_pTexManager) + 8);
    g_planeObj.position.Set(-1600.0f, 15.0f, -600.0f);
    g_planeObj.SetAccel(0, 0.05f);
}
