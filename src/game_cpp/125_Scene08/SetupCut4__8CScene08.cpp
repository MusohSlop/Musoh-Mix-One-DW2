/* Scene08.cpp: CScene08::SetupCut4 */
#include "125_Scene08.h"

static __inline__ void Attach251(Human251 *owner, ModelData251 *model, MotionData251 *motion, int bone)
{
    if (model) {
        Actor251 *w = &owner->weapon[0];
        w->SetModel(model);
        SetMotion__13CBaseModelObjP11CMotionData(w, motion);
        w->SetActive(true);
        w->Visible(true);
        w->Attach(owner, bone);
    } else {
        Actor251 *w = &owner->weapon[0];
        w->SetActive(false);
        w->Visible(false);
        w->Detach();
    }
}

extern "C" void SetupCut4__8CScene08(Scene251 *s)
{
    Actor251 **others = s->others;
    int i;
    for (i = 0; i < 3; i++) {
        s->actors[i]->Visible(i == 1);
        s->actors[i]->Enable(i == 1);
        s->actors[i]->ResetCloth();
    }
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(19, _10CBaseScene$m_clothArray);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[1], _13CSceneManager$m_motionArray[216]);
    Human251 *a = s->actors[1];
    ModelData251 *model = _13CSceneManager$m_modelArray[47];
    MotionData251 *motion = _13CSceneManager$m_motionArray[179];
    int bone = 25;
    bool small = a->model->data->bones < 33;
    if (small) bone = 18;
    Attach251(a, model, motion, bone);
    a->weapon[1].Show(false);
    for (i = 0; i < 12; i++) {
        others[i]->Visible(false);
        others[i]->Enable(false);
    }
}
