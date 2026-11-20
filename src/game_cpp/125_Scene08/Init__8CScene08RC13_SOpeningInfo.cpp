/* Scene08.cpp: CScene08::Init. Actor/weapon layouts from include/125_Scene08.h. */
#pragma interface
#include "125_Scene08.h"

struct Scene08Info { int leader[3], stage, time, weather; };
struct _SOpeningInfo { char pad0[0x88]; Scene08Info scene; char pad1[0xd0 - 0x88 - sizeof(Scene08Info)]; int skip; };
class CScene08 {
public:
    int unknown;
    Human251 *actors[3];
    Human251 *others[12];
    int frames[7];

    void Init(const _SOpeningInfo &);
    void SetupCut6();
};
struct CVector { typedef float Row[4]; Row v; CVector(float x, float y, float z, float w = 1) { v[0] = x; v[1] = y; v[2] = z; v[3] = w; } operator Row &() { return v; } };
class CEffect3D; class CLightManager; class CCamera; class CLocus;

extern Human251 *_10CBaseScene$m_leaderArray[4099];
extern Human251 *_10CBaseScene$m_soldierArray[4099];
extern int _13CSceneManager$m_nCurrentTick;
extern float g_fPI;
extern CEffect3D *_10CBaseScene$m_pEffect3D;
extern CLocus *_10CBaseScene$m_pLocus;
extern CLightManager *_13CSceneManager$m_pLightManager;
extern CCamera *_13CSceneManager$m_pCamera;
extern "C" int rand(void);
extern "C" int CreateLocus__6CLocusiiP13CBaseModelObjii(CLocus *, int, int, Actor251 *, int, int);
extern "C" void CreateSun__9CEffect3DPf(CEffect3D *, float *);
extern "C" void InitStage__2SRi7OP_TIME10OP_WEATHERfb(int, int, int, float, bool);
extern "C" void SetParallelLight__13CSceneManager(CScene08 *);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(CLightManager *, CCamera *, int, int, int);
extern "C" void Trace__FPCce(const char *, ...);

static __inline__ void Attach08(Human251 *owner, ModelData251 *model, MotionData251 *motion, int bone)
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
static __inline__ void Attach08b(Human251 *owner, ModelData251 *model, MotionData251 *motion, int bone)
{
    if (model) {
        Actor251 *w = &owner->weapon[1];
        w->SetModel(model);
        SetMotion__13CBaseModelObjP11CMotionData(w, motion);
        w->SetActive(true);
        w->Visible(true);
        w->Attach(owner, bone);
    } else {
        Actor251 *w = &owner->weapon[1];
        w->SetActive(false);
        w->Visible(false);
    }
}
static __inline__ void AttachPair08(Human251 *a,ModelData251 *model,MotionData251 *right,MotionData251 *left) {
 int bone=25,bone2=16;bool small=a->model->data->bones<33;if(small)bone=18;if(!small)bone2=23;
 Attach08(a,model,right,bone);Attach08b(a,model,left,bone2);
}
static __inline__ void Hide08(Human251 *a) { Actor251 *w=&a->weapon[1];w->SetActive(false);w->Visible(false); }
static __inline__ int Bone08(Human251 *a)
{
    int bone = 25;
    bool small = a->model->data->bones < 33;
    if (small) bone = 18;
    return bone;
}

/* Motion descriptor viewed as in the exact CScene03::Init: header pointer / unsigned address union. */
union MotionView08 { MotionHeader251 *header; unsigned int address; };
static __inline__ int Frames08(MotionData251 *m) { return reinterpret_cast<MotionView08 *>(m)->header->frames; }

void CScene08::Init(const _SOpeningInfo &opening)
{
    CScene08 *s = this;
    const Scene08Info &info = opening.scene;
    Human251 **others = s->others;
    int i;

    _13CSceneManager$m_nCurrentTick = 0;
    for (i = 0; i < 3; i++) {
        bool on = i == 0;
        Human251 *a = _10CBaseScene$m_leaderArray[info.leader[i]];
        s->actors[i] = a;
        s->actors[i]->Visible(on);
        s->actors[i]->Enable(on);
        s->actors[i]->ResetCloth();
    }
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(16, _10CBaseScene$m_clothArray);

    int weapon[3];
    weapon[0] = 44;
    weapon[2] = 47;
    weapon[1] = 47;
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[0], _13CSceneManager$m_motionArray[182]);
    {
        Human251 *a = s->actors[0];
        Attach08(a, _13CSceneManager$m_modelArray[weapon[0]], _13CSceneManager$m_motionArray[195], Bone08(a));
        Hide08(a);
    }
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[1], _13CSceneManager$m_motionArray[200]);
    {
        Human251 *a = s->actors[1];
        Attach08(a, _13CSceneManager$m_modelArray[weapon[1]], _13CSceneManager$m_motionArray[179], Bone08(a));
        Hide08(a);
    }
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[2], _13CSceneManager$m_motionArray[208]);
    AttachPair08(s->actors[2], _13CSceneManager$m_modelArray[weapon[2]], _13CSceneManager$m_motionArray[181], _13CSceneManager$m_motionArray[180]);
    {
        Human251 **slot = s->actors;
        const int *weaponId = weapon;
        for (i = 0; i < 3; ++i, ++slot, ++weaponId) {
            Actor251 *w0 = &(*slot)->weapon[0];
            CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus, i * 2, *weaponId, w0->visible ? w0 : 0, 0, 1);
            Actor251 *w1 = &(*slot)->weapon[1];
            CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus, i * 2 + 1, *weaponId, w1->visible ? w1 : 0, 0, 1);
        }
    }
    MotionData251 **motion_table = _13CSceneManager$m_motionArray;
    for (i = 0; i < 12; i++) {
        others[i] = _10CBaseScene$m_soldierArray[i];
        others[i]->Visible(true);
        others[i]->Enable(true);
        SetMotion__13CBaseModelObjP11CMotionData(others[i], motion_table[183 + i]);
        if (i != 3 && i != 7 && i != 11) {
            Human251 *a = others[i];
            Attach08(a, _13CSceneManager$m_modelArray[45], motion_table[179], Bone08(a));
            Hide08(a);
        }
        others[i]->motion.current = _13CSceneManager$m_nCurrentTick;
    }
    {
        Human251 *o = s->others[3];
        ModelData251 *model = _13CSceneManager$m_modelArray[43]; unsigned ma = (unsigned)_13CSceneManager$m_motionArray; ma += 196 * 4; MotionData251 *motion = *(MotionData251 **)ma; int bone = Bone08(o);
        Attach08(o, model, motion, bone);
        Hide08(o);
    }
    {
        Human251 *o = s->others[7];
        ModelData251 *model = _13CSceneManager$m_modelArray[43]; MotionData251 *motion = motion_table[197]; int bone = Bone08(o);
        Attach08(o, model, motion, bone);
        Hide08(o);
    }
    {
        Human251 *o = s->others[11];
        ModelData251 *model = _13CSceneManager$m_modelArray[43]; MotionData251 *motion = motion_table[198]; int bone = Bone08(o);
        Attach08(o, model, motion, bone);
        Hide08(o);
    }

    SetParallelLight__13CSceneManager(s);
    SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,
        _13CSceneManager$m_pCamera, info.time, info.weather, 8);
    MotionData251 *m1 = _13CSceneManager$m_motionArray[199], *m2 = _13CSceneManager$m_motionArray[207], *m3 = _13CSceneManager$m_motionArray[215], *m4 = _13CSceneManager$m_motionArray[217], *m5 = _13CSceneManager$m_motionArray[219], *m6 = _13CSceneManager$m_motionArray[222];
    s->frames[1] = Frames08(m1);
    s->frames[2] = Frames08(m2);
    s->frames[3] = Frames08(m3);
    s->frames[4] = Frames08(m4);
    s->frames[5] = Frames08(m5);
    int final_frames = Frames08(m6);
    s->frames[0] = 0;
    s->frames[6] = final_frames;

    float angle = g_fPI * 0.5f;
    if (!opening.skip) {
        int n = rand() % 9;
        if (info.stage == 56 && n == 7) n = 6;
        else if (info.stage == 59 && n < 3) n += 3;
        angle = -g_fPI + n * g_fPI / 9.0f;
    }
    InitStage__2SRi7OP_TIME10OP_WEATHERfb(info.stage, info.time, info.weather, angle, false);
    if (info.weather == 0 && (unsigned)info.time < 2) {
        CVector sun(-4000.0f, -2500.0f, 8000.0f);
        CreateSun__9CEffect3DPf(_10CBaseScene$m_pEffect3D, sun);
    }
    Trace__FPCce("(Scene08::Init) ... OK\n");
}
