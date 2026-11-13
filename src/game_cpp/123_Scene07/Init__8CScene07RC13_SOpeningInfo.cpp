/* Scene07.cpp: CScene07::Init(const SOpeningInfo &): leaders and soldiers with their weapons. */
#include "123_Scene07.h"

struct OpeningInfo207 { char pad0[100]; int leader[7]; };

extern Human207 *_10CBaseScene$m_leaderArray[];
extern "C" void Unit__7CMatrix(void *);
extern "C" void SetupCut1__8CScene07(Scene207 *);
extern "C" void Trace__FPCce(const char *, ...);

/* Weapon 0 of a human: the given model on the hand bone (18 for small skeletons), or none. */
static __inline__ void Arm207(Human207 *owner, ModelData207 *model, MotionData207 *motion)
{
    int bone = 25;
    bool small = owner->model->data->bones < 33;
    if (small)
        bone = 18;
    if (model) {
        Actor207 *w = &owner->weapon[0];
        w->model = model;
        SetMotion__13CBaseModelObjP11CMotionData(w, motion);
        w->active = true;
        w->visible = true;
        w->parent = owner;
        w->bone = bone;
    } else {
        Actor207 *w = &owner->weapon[0];
        w->active = false;
        w->visible = false;
        w->parent = 0;
    }
    owner->weapon[1].Show(false);
}

extern "C" void Init__8CScene07RC13_SOpeningInfo(Scene207 *s, const OpeningInfo207 &info)
{
    Human207 **soldiers;
    int i;

    _13CSceneManager$m_nCurrentTick = 0;
    soldiers = s->soldiers;
    for (i = 0; i < 7; i++) {
        s->actors[i] = _10CBaseScene$m_leaderArray[info.leader[i]];
        Unit__7CMatrix(s->actors[i]);
        s->actors[i]->Visible(i == 0);
        s->actors[i]->SetDraw(false, i == 0);
        s->actors[i]->ResetCloth();
    }
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[0], _13CSceneManager$m_motionArray[121]);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[1], _13CSceneManager$m_motionArray[122]);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[2], _13CSceneManager$m_motionArray[123]);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[3], _13CSceneManager$m_motionArray[125]);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[4], _13CSceneManager$m_motionArray[126]);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[5], _13CSceneManager$m_motionArray[127]);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[6], _13CSceneManager$m_motionArray[124]);
    Arm207(s->actors[0], _13CSceneManager$m_modelArray[40], _13CSceneManager$m_motionArray[135]);
    Arm207(s->actors[1], _13CSceneManager$m_modelArray[31], _13CSceneManager$m_motionArray[136]);
    Arm207(s->actors[2], _13CSceneManager$m_modelArray[41], _13CSceneManager$m_motionArray[137]);
    Arm207(s->actors[3], _13CSceneManager$m_modelArray[34], _13CSceneManager$m_motionArray[139]);
    Arm207(s->actors[4], _13CSceneManager$m_modelArray[33], _13CSceneManager$m_motionArray[139]);
    Arm207(s->actors[5], _13CSceneManager$m_modelArray[36], _13CSceneManager$m_motionArray[138]);
    Arm207(s->actors[6], _13CSceneManager$m_modelArray[47], _13CSceneManager$m_motionArray[139]);

    for (i = 0; i < nMaxSoldier; i++) {
        Human207 **src = _10CBaseScene$m_soldierArray;
        soldiers[i] = src[i];
        Unit__7CMatrix(soldiers[i]);
        soldiers[i]->Visible(false);
        soldiers[i]->SetDraw(false, false);
        if ((rand() & 1) == 0) {
            SetMotion__13CBaseModelObjP11CMotionData(soldiers[i], _13CSceneManager$m_motionArray[128]);
            Arm207(soldiers[i], _13CSceneManager$m_modelArray[45], _13CSceneManager$m_motionArray[139]);
        } else {
            SetMotion__13CBaseModelObjP11CMotionData(soldiers[i], _13CSceneManager$m_motionArray[129]);
            Arm207(soldiers[i], _13CSceneManager$m_modelArray[43], _13CSceneManager$m_motionArray[140]);
        }
    }
    SetupCut1__8CScene07(s);
    s->cut = 0;
    s->ticks[0] = _13CSceneManager$m_motionArray[141]->Header()->frames;
    s->ticks[1] = _13CSceneManager$m_motionArray[142]->Header()->frames;
    s->ticks[2] = _13CSceneManager$m_motionArray[175]->Header()->frames;
    s->ticks[3] = _13CSceneManager$m_motionArray[178]->Header()->frames;
    Trace__FPCce("(Scene07::Init) ... OK\n");
}
