/* Scene06.cpp: CScene06::Init. Actor/weapon layouts as in the exact Scene08 cut setups. */
struct ModelHeader206 { char pad0[16]; int bones; };
struct ModelData206 { ModelHeader206 *data; };
struct MotionData206;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj206 {
    char dw2_a0[0] __attribute__((aligned(16)));
#else
struct BaseObj206 {
#endif
    char pad0[86];
    unsigned char visible, pad1, draw;
    char pad2[3];
    void *vtbl;
    void Visible(bool b) { visible = b; }
};
struct Actor206 : BaseObj206 {
    char pad2[128];
    Actor206 *parent;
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
    ModelData206 *model;
    int pad4;
    bool active;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    char pad5[56];
#else
    char pad5[32];
#endif
    void Attach(Actor206 *p, int n) { parent = p; bone = n; }
    void Detach() { parent = 0; }
    void SetActive(bool b) { active = b; }
    void SetModel(ModelData206 *p) { model = p; }
    void Show(bool b) { visible = b; active = b; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth206 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12]; bool reset; };
#else
struct Cloth206 { char pad[0x80b0]; bool reset; };
#endif
struct Human206 : Actor206 {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    void *secondary[3];
#else
    char secondary[16];
#endif
    Actor206 weapon[2];
    int pad6;
    Cloth206 *cloth[4];
    int count;
    void ResetCloth() { for (int i = 0; i < count; i++) cloth[i]->reset = true; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene206 { void *unknown; Human206 *actor; };
#else
struct Scene206 { int unknown; Human206 *actor; };
#endif
struct SceneInfo206 { int leader; int time; int weather; };
struct OpeningInfo206 { char pad0[88]; SceneInfo206 scene; };
struct Sprite206 { char pad[240]; int id, pad2, enabled; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the sprite manager's first sprite pointer at 0x8010 (4096 pointers before it: tools/pc_port/m64_views.py) */
struct SpriteManager206 { char pad[0x8010]; Sprite206 *sprite; };
#else
struct SpriteManager206 { char pad[0x400c]; Sprite206 *sprite; };
#endif
struct Locus206;
struct Effect2D206;
struct Color206 { unsigned char r, g, b, a; };

extern SpriteManager206 *_13CSceneManager$m_pSpriteManager;
extern int _13CSceneManager$m_nCurrentTick;
extern Human206 *_10CBaseScene$m_leaderArray[];
extern Cloth206 *_10CBaseScene$m_clothArray[4099];
extern MotionData206 *_13CSceneManager$m_motionArray[515];
extern ModelData206 *_13CSceneManager$m_modelArray[515];
extern MotionData206 *_10CBaseScene$m_pCameraMotion;
extern Locus206 *_10CBaseScene$m_pLocus;
extern Effect2D206 *_10CBaseScene$m_pEffect2D;
extern void *_13CSceneManager$m_pLightManager, *_13CSceneManager$m_pCamera;
extern int _nTigerScaleNum;
extern Color206 _vFadeColor;
extern "C" int GetLeaderArea__Fi(int);
extern "C" int GetWeaponID__Fii(int, int);
extern "C" int rand(void);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int, void *);
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor206 *, MotionData206 *);
extern "C" void CreateLocus__6CLocusiiP13CBaseModelObjii(Locus206 *, int, int, Actor206 *, int, int);
extern "C" void g_SetBlurPCRTC__Fi(int);
extern "C" void SetFrameBuffEffectInfo__9CEffect2DUcUci(Effect2D206 *, unsigned char, unsigned char, int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void SetStageVisible__2SRb(int);   /* as defined */
#define SetStageVisible__2SRb(b) (SetStageVisible__2SRb)((bool)(b))   /* the caller passes a bool */
#else
extern "C" void SetStageVisible__2SRb(bool);
#endif
extern "C" void SetSize__7CSpriteff(Sprite206 *, float, float);
extern "C" void SetPosition__7CSpriteff(Sprite206 *, float, float);
extern "C" void Activate__9CClothObjb(Cloth206 *, bool);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(void *, void *, int, int, int);
extern "C" void Trace__FPCce(const char *, ...);

static __inline__ void Attach206(Human206 *owner, ModelData206 *model, MotionData206 *motion, int bone)
{
    if (model) {
        Actor206 *w = &owner->weapon[0];
        w->SetModel(model);
        SetMotion__13CBaseModelObjP11CMotionData(w, motion);
        w->SetActive(true);
        w->Visible(true);
        w->Attach(owner, bone);
    } else {
        Actor206 *w = &owner->weapon[0];
        w->SetActive(false);
        w->Visible(false);
        w->Detach();
    }
}

extern "C" void Init__8CScene06RC13_SOpeningInfo(Scene206 *s, const OpeningInfo206 &oinfo)
{
    const SceneInfo206 &info = oinfo.scene;
    int table[3] = { 1, 10, 17 };
    Sprite206 *spr = _13CSceneManager$m_pSpriteManager->sprite;

    _13CSceneManager$m_nCurrentTick = 0;
    switch (GetLeaderArea__Fi(info.leader)) {
    case 0:
        spr->id = 10;
        break;
    case 1:
        spr->id = 17;
        break;
    case 2:
        spr->id = 1;
        break;
    default:
        spr->id = table[rand() % 3];
        break;
    }
    s->actor = _10CBaseScene$m_leaderArray[info.leader];
    spr->enabled = 1;
    s->actor->Visible(true);
    s->actor->SetActive(true);
    s->actor->ResetCloth();
    InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(9, _10CBaseScene$m_clothArray);

    int weapon = GetWeaponID__Fii(info.leader, 6);
    switch (info.leader) {
    case 21:
        SetMotion__13CBaseModelObjP11CMotionData(s->actor, _13CSceneManager$m_motionArray[114]);
        _10CBaseScene$m_pCameraMotion = _13CSceneManager$m_motionArray[115];
        break;
    case 12:
        SetMotion__13CBaseModelObjP11CMotionData(s->actor, _13CSceneManager$m_motionArray[117]);
        _10CBaseScene$m_pCameraMotion = _13CSceneManager$m_motionArray[118];
        break;
    case 19:
        SetMotion__13CBaseModelObjP11CMotionData(s->actor, _13CSceneManager$m_motionArray[119]);
        _10CBaseScene$m_pCameraMotion = _13CSceneManager$m_motionArray[120];
        break;
    default:
        if (_13CSceneManager$m_motionArray[114]) {
            SetMotion__13CBaseModelObjP11CMotionData(s->actor, _13CSceneManager$m_motionArray[114]);
            _10CBaseScene$m_pCameraMotion = _13CSceneManager$m_motionArray[115];
        } else {
            SetMotion__13CBaseModelObjP11CMotionData(s->actor, _13CSceneManager$m_motionArray[119]);
            _10CBaseScene$m_pCameraMotion = _13CSceneManager$m_motionArray[120];
        }
        break;
    }

    Human206 *a = s->actor;
    ModelData206 *model = _13CSceneManager$m_modelArray[weapon];
    MotionData206 *motion = _13CSceneManager$m_motionArray[116];
    int bone = 25;
    bool small = a->model->data->bones < 33;
    if (small) bone = 18;
    Attach206(a, model, motion, bone);
    a->weapon[1].Show(false);

    Actor206 *w = &s->actor->weapon[0];
    CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus, 0, weapon, w->visible ? w : 0, 0, 1);
    g_SetBlurPCRTC__Fi(1);
    _nTigerScaleNum = 0;
    SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D, 0, 2, 1);
    SetStageVisible__2SRb(false);
    spr = _13CSceneManager$m_pSpriteManager->sprite;
    SetSize__7CSpriteff(spr, 660.0f, 264.0f);
    SetPosition__7CSpriteff(spr, 20.0f, -20.0f);
    _vFadeColor.a = 128;
    Activate__9CClothObjb(_10CBaseScene$m_clothArray[0], true);
    SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,
        _13CSceneManager$m_pCamera, info.time, info.weather, 6);
    Trace__FPCce("(Scene06::Init) ... OK\n");
}
