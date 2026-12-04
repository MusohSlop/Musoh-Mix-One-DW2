/* Scene05.cpp: CScene05::Init. Actor/weapon layouts as in the exact CScene06::Init. */
struct ModelHeader205 { char pad0[16]; int bones; };
struct ModelInfo205 { char pad0[14]; unsigned short id; };
struct ModelData205 { ModelHeader205 *data; ModelInfo205 *info; };
struct MotionData205;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj205 {
    char dw2_a0[0] __attribute__((aligned(16)));
#else
struct BaseObj205 {
#endif
    char pad0[84];
    unsigned short id;
    unsigned char visible, pad1, draw;
    char pad2[3];
    void *vtbl;
    void Visible(bool b) { visible = b; }
    void Draw(bool b) { draw = b; }
};
struct Actor205 : BaseObj205 {
    char pad2[128];
    Actor205 *parent;
    int bone;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
    void *motion[3];
    char pad3[48];
#else
    char motion[16];
    char pad3[28];
#endif
    ModelData205 *model;
    int pad4;
    bool active;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    char pad5[56];
#else
    char pad5[32];
#endif
    void Attach(Actor205 *p, int n) { parent = p; bone = n; }
    void Detach() { parent = 0; }
    void SetActive(bool b) { active = b; }
    void SetModel(ModelData205 *p) { model = p; }
    void Show(bool b) { active = b; visible = b; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth205 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12]; bool reset; };
#else
struct Cloth205 { char pad[0x80b0]; bool reset; };
#endif
struct Human205 : Actor205 {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    void *secondary[3];
#else
    char secondary[16];
#endif
    Actor205 weapon[2];
    int pad6;
    Cloth205 *cloth[4];
    int count;
    void ResetCloth() { for (int i = 0; i < count; i++) cloth[i]->reset = true; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene205 { void *unknown; Human205 *actor; };
#else
struct Scene205 { int unknown; Human205 *actor; };
#endif
struct SceneInfo205 { int leader; int stage; int time; int weather; };
struct OpeningInfo205 { char pad0[72]; SceneInfo205 scene; };
struct Effect3D205;
struct Effect2D205;

extern int _13CSceneManager$m_nCurrentTick;
extern Human205 *_10CBaseScene$m_leaderArray[];
extern Human205 *_10CBaseScene$m_soldierArray[];
extern Cloth205 *_10CBaseScene$m_clothArray[4099];
extern MotionData205 *_13CSceneManager$m_motionArray[515];
extern ModelData205 *_13CSceneManager$m_modelArray[515];
extern ModelData205 *pModelData[];
extern MotionData205 *_10CBaseScene$m_pCameraMotion;
extern Effect3D205 *_10CBaseScene$m_pEffect3D;
extern Effect2D205 *_10CBaseScene$m_pEffect2D;
extern void *_13CSceneManager$m_pLightManager, *_13CSceneManager$m_pCamera;
extern int _nHitCnt;
extern "C" int GetWeaponID__Fii(int, int);
extern "C" int GetOppositeWeapon__Fi(int);
extern "C" int GetWeaponType__Fii(int, int);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int, void *);
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor205 *, MotionData205 *);
extern "C" void SetSmokeObj__9CEffect3DP13CBaseModelObjUc(Effect3D205 *, Actor205 *, unsigned char);
extern "C" void SetSmokeColor__9CEffect3DUcUcUc(Effect3D205 *, unsigned char, unsigned char, unsigned char);
extern "C" void CreateSun__9CEffect3DPf(Effect3D205 *, float *);
extern "C" void SetFrameBuffEffectInfo__9CEffect2DUcUci(Effect2D205 *, unsigned char, unsigned char, int);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(void *, void *, int, int, int);
extern "C" void InitStage__2SRi7OP_TIME10OP_WEATHERfb(int, int, int, float, bool);
extern "C" void Trace__FPCce(const char *, ...);

static __inline__ void Attach205(Human205 *owner, ModelData205 *model, MotionData205 *motion, int bone)
{
    if (model) {
        Actor205 *w = &owner->weapon[0];
        w->SetModel(model);
        SetMotion__13CBaseModelObjP11CMotionData(w, motion);
        w->SetActive(true);
        w->Visible(true);
        w->Attach(owner, bone);
    } else {
        Actor205 *w = &owner->weapon[0];
        w->SetActive(false);
        w->Visible(false);
        w->Detach();
    }
}

static __inline__ void Unarm205(Human205 *owner)
{
    owner->id = _13CSceneManager$m_modelArray[86]->info->id;
    Actor205 *w = &owner->weapon[0];
    w->SetActive(false);
    w->Visible(false);
    w->Detach();
    owner->weapon[1].Show(false);
}

extern "C" void Init__8CScene05RC13_SOpeningInfo(Scene205 *s, const OpeningInfo205 &oinfo)
{
    const SceneInfo205 &info = oinfo.scene;
    int i;

    _13CSceneManager$m_nCurrentTick = 0;
    s->actor = _10CBaseScene$m_leaderArray[info.leader];
    s->actor->Visible(true);
    s->actor->SetActive(true);
    s->actor->ResetCloth();
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(8, _10CBaseScene$m_clothArray);
    s->actor->Draw(true);
    for (i = 0; i < 6; i++) {
        Human205 *p = _10CBaseScene$m_soldierArray[i];
        pModelData[i] = p->model;
        p->SetModel(_13CSceneManager$m_modelArray[86]);
        p->Visible(true);
        _10CBaseScene$m_soldierArray[i]->SetActive(true);
        SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[i], _13CSceneManager$m_motionArray[102 + i]);
        _10CBaseScene$m_soldierArray[i]->Draw(true);
        Unarm205(_10CBaseScene$m_soldierArray[i]);
    }

    int weapon = GetWeaponID__Fii(info.leader, 5);
    int opposite = GetOppositeWeapon__Fi(weapon);
    switch (GetWeaponType__Fii(weapon, 0)) {
    case 0:
    case 1: {
        SetMotion__13CBaseModelObjP11CMotionData(s->actor, _13CSceneManager$m_motionArray[101]);
        Human205 *a = s->actor;
        ModelData205 *model = _13CSceneManager$m_modelArray[weapon];
        MotionData205 *motion = _13CSceneManager$m_motionArray[108];
        int bone = 25;
        bool small = a->model->data->bones < 33;
        if (small) bone = 18;
        Attach205(a, model, motion, bone);
        a->weapon[1].Show(false);
        _10CBaseScene$m_pCameraMotion = _13CSceneManager$m_motionArray[113];
        break;
    }
    case 2: {
        SetMotion__13CBaseModelObjP11CMotionData(s->actor, _13CSceneManager$m_motionArray[100]);
        Human205 *a = s->actor;
        ModelData205 *model = _13CSceneManager$m_modelArray[weapon];
        MotionData205 *motion = _13CSceneManager$m_motionArray[112];
        int bone = 25;
        bool small = a->model->data->bones < 33;
        if (small) bone = 18;
        Attach205(a, model, motion, bone);
        a->weapon[1].Show(false);
        _10CBaseScene$m_pCameraMotion = _13CSceneManager$m_motionArray[113];
        break;
    }
    case 3: {
        SetMotion__13CBaseModelObjP11CMotionData(s->actor, _13CSceneManager$m_motionArray[99]);
        Human205 *a = s->actor;
        ModelData205 *model = _13CSceneManager$m_modelArray[weapon];
        ModelData205 *model2 = _13CSceneManager$m_modelArray[opposite];
        MotionData205 *motion = _13CSceneManager$m_motionArray[111];
        MotionData205 *motion2 = _13CSceneManager$m_motionArray[110];
        int bone = 25, bone2 = 16;
        bool small = a->model->data->bones < 33;
        if (small) bone = 18;
        if (!small) bone2 = 23;
        Attach205(a, model, motion, bone);
        if (model2) {
            Actor205 *w = &a->weapon[1];
            w->SetModel(model2);
            SetMotion__13CBaseModelObjP11CMotionData(w, motion2);
            w->SetActive(true);
            w->Visible(true);
            w->Attach(a, bone2);
        } else {
            a->weapon[1].Show(false);
        }
        _10CBaseScene$m_pCameraMotion = _13CSceneManager$m_motionArray[109];
        break;
    }
    }

    SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D, s->actor, 0);
    SetSmokeColor__9CEffect3DUcUcUc(_10CBaseScene$m_pEffect3D, 60, 55, 40);
    if (info.time == 0) {
        float sun[4];
        sun[0] = 100.0f;
        sun[1] = -2400.0f;
        sun[2] = 5000.0f;
        sun[3] = 1.0f;
        CreateSun__9CEffect3DPf(_10CBaseScene$m_pEffect3D, sun);
    }
    SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D, 3, 5, 1);
    SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,
        _13CSceneManager$m_pCamera, info.time, info.weather, 5);
    const int &stageField = info.stage;
    int stage = stageField;
    _nHitCnt = 0;
    InitStage__2SRi7OP_TIME10OP_WEATHERfb(stage, info.time, info.weather, 0.0f, false);
    Trace__FPCce("(Scene05::Init) ... OK\n");
}
