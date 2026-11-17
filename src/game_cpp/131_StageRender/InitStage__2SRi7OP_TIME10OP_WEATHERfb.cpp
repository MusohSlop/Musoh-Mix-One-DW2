/* StageRender.cpp: SR::InitStage(int, OP_TIME, OP_WEATHER, float, bool) - selects the stage
   models: ground [0], sea/sky [2..5] (texture by time of day), the stage's props [6..] placed
   from the POSTBL_* tables, and the optional second ground model [1]. */
#include "131_StageRender.h"

extern const SPosTbl POSTBL_KANTO1_KANTO_TREE[25];
extern const SPosTbl POSTBL_KANTO1_KANTO_POT[8];
extern const SPosTbl POSTBL_KOUKIN1_KOUKIN_TREE[11];
extern const SPosTbl POSTBL_KOUKIN1_KOUKIN_TENT[8];
extern const SPosTbl POSTBL_CHOUHAN1_CHOUHAN_TREE[6];
extern const SPosTbl POSTBL_KOROUKAN_KOROUKAN_HATA[6];
extern const SPosTbl POSTBL_KOROUKAN_KOROUKAN_TREE[7];
extern const SPosTbl POSTBL_SEKIHEKI_SEKIHEKI_SHIP1[8];
extern const SPosTbl POSTBL_SEKIHEKI_SEKIHEKI_SHIP2[3];
extern const SPosTbl POSTBL_JYOUNAI_OKI_JOUNAI_OKI[10];
static inline void SetStageObject(CPtrArray<CFixModelObj, 4096> &stage, int first, int count, int model, const SPosTbl *tbl, float rot)
{
    const float *r = &tbl->rx, *t = &tbl->x;
    for (int i = 0; i < count; i++) {
        CFixModelObj *obj = stage[first + i];
        obj->m_pModel = _13CSceneManager$m_modelArray[model];
        obj->m_matrix.Unit();
        obj->m_matrix.RotateX(r[i * 6]);
        obj->m_matrix.RotateY(r[i * 6 + 1]);
        obj->m_matrix.RotateZ(r[i * 6 + 2]);
        obj->m_matrix.Translate(CVector(t[i * 6], t[i * 6 + 1], t[i * 6 + 2], 0));
        obj->m_matrix.RotateX(g_fPI);
        obj->m_matrix.RotateY(rot);
    }
}

extern "C" void InitStage__2SRi7OP_TIME10OP_WEATHERfb(int id, OP_TIME time, OP_WEATHER weather, float rot, bool chunk)
{
    CFixModelObj *obj;

    g_fRotate = rot;
    g_nStageID = id;
    if (id == -1)
        return;
    CPtrArray<CFixModelObj, 4096> &stage = _10CBaseScene$m_stageArray;
    g_bVisible = 1;
    obj = stage[0];
    obj->m_pModel = _13CSceneManager$m_modelArray[id];
    obj->SetDefaultMatrix();
    stage[0]->m_matrix.RotateY(rot);
    for (int i = 0; i < 4; i++) {
        CFixModelObj2 *o = (CFixModelObj2 *)stage[2 + i];
        o->m_bVisible = 1;
        if (i < 2)
            o->m_texture = _13CSceneManager$m_pTexManager->m_baseTexture + time * 2;
        else
            o->m_texture = _13CSceneManager$m_pTexManager->m_baseTexture + time * 2 + 1;
    }

    CModelData *model = 0;
    switch (id) {
    case 55:
        SetStageObject(stage, 6, 25, 63, POSTBL_KANTO1_KANTO_TREE, rot);
        SetStageObject(stage, 31, 8, 64, POSTBL_KANTO1_KANTO_POT, rot);
        model = _13CSceneManager$m_modelArray[65];
        break;
    case 81:
        for (int i = 2; i < 6; i++)
            stage[i]->m_bVisible = 0;
        break;
    case 56:
        SetStageObject(stage, 6, 6, 66, POSTBL_CHOUHAN1_CHOUHAN_TREE, rot);
        model = _13CSceneManager$m_modelArray[67];
        break;
    case 57:
        model = _13CSceneManager$m_modelArray[68];
        break;
    case 60:
        SetStageObject(stage, 6, 8, 75, POSTBL_SEKIHEKI_SEKIHEKI_SHIP1, rot);
        SetStageObject(stage, 14, 3, 76, POSTBL_SEKIHEKI_SEKIHEKI_SHIP2, rot);
        model = _13CSceneManager$m_modelArray[77];
        break;
    case 59:
        SetStageObject(stage, 6, 7, 72, POSTBL_KOROUKAN_KOROUKAN_TREE, rot);
        SetStageObject(stage, 13, 6, 73, POSTBL_KOROUKAN_KOROUKAN_HATA, rot);
        model = _13CSceneManager$m_modelArray[74];
        break;
    case 61:
        SetStageObject(stage, 6, 10, 78, POSTBL_JYOUNAI_OKI_JOUNAI_OKI, rot);
        model = _13CSceneManager$m_modelArray[79];
        break;
    default:
        SetStageObject(stage, 6, 11, 69, POSTBL_KOUKIN1_KOUKIN_TREE, rot);
        SetStageObject(stage, 17, 8, 70, POSTBL_KOUKIN1_KOUKIN_TENT, rot);
        model = _13CSceneManager$m_modelArray[71];
        break;
    }
    obj = stage[1];
    if (model) {
        obj->m_pModel = model;
        obj->SetDefaultMatrix();
        stage[1]->m_bVisible = 1;
        stage[1]->m_matrix.RotateY(rot);
        stage[1]->m_bChunk = chunk;
    } else {
        obj->m_bVisible = 0;
    }
}
