/* Scene08.cpp: CScene08::SetupCut6 */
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

static __inline__ void StartMotion251(Motion251 *sm, MotionData251 *m)
{
    sm->data = m;
    int last = m->data->frames - 1;
    sm->current = 0;
    sm->first = 0;
    sm->end = last;
}

struct _SOpeningInfo;

class CScene08 {
public:
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    void *unknown;              /* PC: the vtable pointer */
#else
    int unknown;
#endif
    Human251 *actors[3];
    Human251 *others[12];
    int frames[7];

    void Init(const _SOpeningInfo &);
    void SetupCut6();
};

void CScene08::SetupCut6()
{
    for (int i = 0; i < 3; i++) {
        actors[i]->Visible(i == 0);
        actors[i]->Enable(i == 0);
        actors[i]->ResetCloth();
    }
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(21, _10CBaseScene$m_clothArray);
    SetMotion__13CBaseModelObjP11CMotionData(actors[0], _13CSceneManager$m_motionArray[220]);
    {
        Human251 *h = actors[0];
        MotionData251 *m = _13CSceneManager$m_motionArray[223];
        h->secondary.data = m;
        if (m)
            StartMotion251(&h->secondary, m);
    }
    Human251 *a = actors[0];
    ModelData251 *model = _13CSceneManager$m_modelArray[44];
    MotionData251 *motion = _13CSceneManager$m_motionArray[221];
    int bone = 25;
    bool small = a->model->data->bones < 33;
    if (small) bone = 18;
    Attach251(a, model, motion, bone);
    a->weapon[1].Show(false);
}
