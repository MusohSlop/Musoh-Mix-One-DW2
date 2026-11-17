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
/* places stage[first .. first+count-1] from a POSTBL_* table; the table is named directly (the
   symbol, not a pointer), so loop.c reduces its fields into two address givs (tbl+20, tbl+16) */
#define SET_STAGE_OBJECT(first, count, model, tbl) \
    for (int i = first; i < first + count; i++) { \
        CFixModelObj *obj = stage[i]; \
        obj->m_pModel = _13CSceneManager$m_modelArray[model]; \
        obj->m_matrix.Unit(); \
        obj->m_matrix.RotateX(tbl[i - first].rx); \
        obj->m_matrix.RotateY(tbl[i - first].ry); \
        obj->m_matrix.RotateZ(tbl[i - first].rz); \
        obj->m_matrix.Translate(CVector(tbl[i - first].x, tbl[i - first].y, tbl[i - first].z, 0)); \
        obj->m_matrix.RotateX(g_fPI); \
        obj->m_matrix.RotateY(rot); \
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
        int tex;
        if (i < 2)
            tex = _13CSceneManager$m_pTexManager->m_baseTexture + time * 2;
        else
            tex = _13CSceneManager$m_pTexManager->m_baseTexture + time * 2 + 1;
        o->m_texture = tex;
    }

    CModelData *model = 0;
    switch (id) {
    case 55:
        SET_STAGE_OBJECT(6, 25, 63, POSTBL_KANTO1_KANTO_TREE)
        SET_STAGE_OBJECT(31, 8, 64, POSTBL_KANTO1_KANTO_POT)
        model = _13CSceneManager$m_modelArray[65];
        break;
    case 81:
        for (int i = 2; i < 6; i++)
            stage[i]->m_bVisible = 0;
        break;
    case 56:
        SET_STAGE_OBJECT(6, 6, 66, POSTBL_CHOUHAN1_CHOUHAN_TREE)
        model = _13CSceneManager$m_modelArray[67];
        break;
    case 57:
        model = _13CSceneManager$m_modelArray[68];
        break;
    case 60:
        SET_STAGE_OBJECT(6, 8, 75, POSTBL_SEKIHEKI_SEKIHEKI_SHIP1)
        SET_STAGE_OBJECT(14, 3, 76, POSTBL_SEKIHEKI_SEKIHEKI_SHIP2)
        model = _13CSceneManager$m_modelArray[77];
        break;
    case 59:
        SET_STAGE_OBJECT(6, 7, 72, POSTBL_KOROUKAN_KOROUKAN_TREE)
        SET_STAGE_OBJECT(13, 6, 73, POSTBL_KOROUKAN_KOROUKAN_HATA)
        model = _13CSceneManager$m_modelArray[74];
        break;
    case 61:
        SET_STAGE_OBJECT(6, 10, 78, POSTBL_JYOUNAI_OKI_JOUNAI_OKI)
        model = _13CSceneManager$m_modelArray[79];
        break;
    default:
        SET_STAGE_OBJECT(6, 11, 69, POSTBL_KOUKIN1_KOUKIN_TREE)
        SET_STAGE_OBJECT(17, 8, 70, POSTBL_KOUKIN1_KOUKIN_TENT)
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
