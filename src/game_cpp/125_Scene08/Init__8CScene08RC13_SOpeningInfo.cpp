/* Scene08.cpp: CScene08::Init. */
#pragma interface
/* Layouts of include/125_Scene08.h with the actor active member as int (as in the exact Scene01/09/10 Inits):
   its alias set orders the weapon stores against the int loads. */
struct ModelHeader251 { char pad0[16]; int bones; };
struct MotionHeader251 { char pad0[28]; int frames; };
struct ModelData251 { ModelHeader251 *data; };
struct MotionData251 { MotionHeader251 *data; };
struct Motion251 {
    MotionData251 *data;
    int first, end, current;
    void Assign(MotionData251 *m) { data = m; if (m) { int last = m->data->frames - 1; current = 0; first = 0; end = last; } }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj251 {
    char dw2_a0[0] __attribute__((aligned(16)));
#else
struct BaseObj251 {
#endif
    char pad0[86];
    unsigned char visible, pad1, draw;
    char pad2[3];
    virtual ~BaseObj251();
    void Visible(bool b) { visible = b; }
};
struct Actor251 : BaseObj251 {
    char pad2[128];
    Actor251 *parent;
    int bone;
    Motion251 motion;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
    char pad3[48];
#else
    char pad3[28];
#endif
    ModelData251 *model;
    int pad4;
    int active;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    char pad5[56];
#else
    char pad5[32];
#endif
    void Attach(Actor251 *p, int n) { parent = p; bone = n; }
    void Detach() { parent = 0; }
    void SetActive(bool b) { active = b; }
    void SetModel(ModelData251 *p) { model = p; }
    void Show(bool b) { active = b; visible = b; }
    void Enable(bool b) { active = b; draw = b; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth251 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12]; bool reset; };
#else
struct Cloth251 { char pad[0x80b0]; bool reset; };
#endif
struct Human251 : Actor251 {
    Motion251 secondary;
    Actor251 weapon[2];
    int pad6;
    Cloth251 *cloth[4];
    int count;
    void ResetCloth() { for (int i = 0; i < count; i++) cloth[i]->reset = true; }
};

extern MotionData251 *_13CSceneManager$m_motionArray[515];
extern ModelData251 *_13CSceneManager$m_modelArray[515];
extern char _10CBaseScene$m_clothArray[16396];
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor251 *, MotionData251 *);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int, void *);

struct Scene08Info { int leader[3], stage, time, weather; };
struct _SOpeningInfo { char pad0[0x88]; Scene08Info scene; char pad1[0xd0 - 0x88 - sizeof(Scene08Info)]; int skip; };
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

static __inline__ void Single08(Human251*a,ModelData251*model,MotionData251*motion){
 Attach08(a,model,motion,Bone08(a));Hide08(a);
}
static __inline__ Actor251 *Shown08(Actor251 *r){if(!r->visible)r=0;return r;}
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
    Single08(s->actors[0], _13CSceneManager$m_modelArray[weapon[0]], _13CSceneManager$m_motionArray[195]);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[1], _13CSceneManager$m_motionArray[200]);
    Single08(s->actors[1], _13CSceneManager$m_modelArray[weapon[1]], _13CSceneManager$m_motionArray[179]);
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[2], _13CSceneManager$m_motionArray[208]);
    AttachPair08(s->actors[2], _13CSceneManager$m_modelArray[weapon[2]], _13CSceneManager$m_motionArray[181], _13CSceneManager$m_motionArray[180]);
    {
        Human251 **slot = s->actors;
        const int *weaponId;
        int oddLocus;
        for (i = 0, oddLocus = 1, weaponId = weapon; i < 3; ++i, oddLocus += 2, ++slot, ++weaponId) {
            CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus, i * 2, *weaponId, Shown08(&(*slot)->weapon[0]), 0, 1);
            CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus, oddLocus, *weaponId, Shown08(&(*slot)->weapon[1]), 0, 1);
        }
    }
    for (i = 0; i < 12; i++) {
        Human251 **slot = &others[i];
        *slot = _10CBaseScene$m_soldierArray[i];
        (*slot)->Visible(true);
        (*slot)->Enable(true);
        SetMotion__13CBaseModelObjP11CMotionData(*slot, _13CSceneManager$m_motionArray[183 + i]);
        if (i != 3 && i != 7 && i != 11) Single08(*slot, _13CSceneManager$m_modelArray[45], _13CSceneManager$m_motionArray[179]);
        (*slot)->motion.current = _13CSceneManager$m_nCurrentTick;
    }
    Single08(s->others[3], _13CSceneManager$m_modelArray[43], _13CSceneManager$m_motionArray[196]);
    Single08(s->others[7], _13CSceneManager$m_modelArray[43], _13CSceneManager$m_motionArray[197]);
    Single08(s->others[11], _13CSceneManager$m_modelArray[43], _13CSceneManager$m_motionArray[198]);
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
