#ifndef DW2_123_SCENE07_H
#define DW2_123_SCENE07_H
/* Scene07.cpp (opening cut scene 7). Layouts from the exact Scene07 units (slot-D D258, D273)
   and the Scene08 cut setups. */
struct ModelHeader207 { char pad0[16]; int bones; };
struct MotionHeader207 { char pad0[28]; int frames; };
struct ModelData207 { ModelHeader207 *data; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the motion data's header pointer and the motion's data pointer typed (CMotionData, SMotionInfo2) */
struct MotionData207 { MotionHeader207 *data; MotionHeader207 *Header() const { return data; } };
struct Motion207 {
    MotionData207 *data;
    int first, end, current;
    void Current(int n) { current = n; }
    void Assign(MotionData207 *m) { MotionHeader207 *h = m->Header(); data = m; int last = h->frames - 1; current = 0; first = 0; end = last; }
};
#else
struct MotionData207 { unsigned int data; MotionHeader207 *Header() const { return (MotionHeader207 *)data; } };
struct Motion207 {
    unsigned int data;
    int first, end, current;
    void Current(int n) { current = n; }
    void Assign(MotionData207 *m) { MotionHeader207 *h = m->Header(); data = (unsigned int)m; int last = h->frames - 1; current = 0; first = 0; end = last; }
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth207 { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12]; bool reset; };
#else
struct Cloth207 { char pad[0x80b0]; bool reset; };
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Actor207 {
    char dw2_a0[0] __attribute__((aligned(16)));
#else
struct Actor207 {
#endif
    char pad0[86];
    unsigned char visible, pad1, draw;
    char pad2[3];
    void *vtbl;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    char pad3[136];
#else
    char pad3[128];
#endif
    Actor207 *parent;           /* 0xe0 */
    int bone;                   /* 0xe4 */
    Motion207 motion;           /* 0xe8 */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    char pad4[48];
#else
    char pad4[28];
#endif
    ModelData207 *model;        /* 0x114 */
    int pad5;
    int active;                /* 0x11c */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
    char pad6[56];
#else
    char pad6[32];
#endif
    void Visible(bool b) { visible = b; }
    void Enable(bool b) { active = b; draw = b; }
    void Show(bool b) { active = b; visible = b; }
    void SetDraw(bool d, bool a) { active = a; draw = d; }
};
struct Horse207 : Actor207 {
    Motion207 secondary;        /* 0x140 */
};
struct Human207 : Actor207 {
    Motion207 secondary;        /* 0x140 */
    Actor207 weapon[2];         /* 0x150 */
    int pad7;
    Cloth207 *cloth[4];         /* 0x3d4 */
    int count;                  /* 0x3e4 */
    void ResetCloth() { for (int i = 0; i < count; i++) cloth[i]->reset = true; }
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene207 { void *unknown; Human207 *actors[7]; Human207 *soldiers[16]; int ticks[4]; int cut; };
#else
struct Scene207 { int unknown; Human207 *actors[7]; Human207 *soldiers[16]; int ticks[4]; int cut; };
#endif

struct Effect207;
extern Effect207 *_10CBaseScene$m_pEffect3D, *_10CBaseScene$m_pEffect2D;
extern Horse207 *_10CBaseScene$m_horseArray[4099];
extern Cloth207 *_10CBaseScene$m_clothArray[4099];
extern MotionData207 *_13CSceneManager$m_motionArray[515];
extern ModelData207 *_13CSceneManager$m_modelArray[515];
extern Human207 *_10CBaseScene$m_soldierArray[];
extern int _13CSceneManager$m_nCurrentTick, nMaxSoldier;
extern bool _23CEulerGlobalInteraction$s_bUseWorldWind;
struct Sprite207 { char pad[240]; int id, pad2, enabled; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
struct SpriteManager207 { char pad[0x8010]; Sprite207 *sprite; };
#else
struct SpriteManager207 { char pad[0x400c]; Sprite207 *sprite; };
#endif
extern SpriteManager207 *_13CSceneManager$m_pSpriteManager;
extern void *_13CSceneManager$m_pLightManager, *_13CSceneManager$m_pCamera;
extern "C" int rand(void);
extern "C" void SetSmokeColor__9CEffect3DUcUcUc(Effect207 *, unsigned char, unsigned char, unsigned char);
extern "C" void SetFrameBuffEffectInfo__9CEffect2DUcUci(Effect207 *, unsigned char, unsigned char, int);
extern "C" void InitStage__2SRi7OP_TIME10OP_WEATHERfb(int, int, int, float, bool);
extern "C" void SetSunDisp__9CEffect3Di(Effect207 *, int);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(void *, void *, int, int, int);
extern "C" void ClearSmoke__9CEffect3D(Effect207 *);
extern "C" void SetSmokeAutoMove__9CEffect3DUc(Effect207 *, unsigned char);
extern "C" void ClearFrameBuffEffect__9CEffect2D(Effect207 *);
extern "C" void SetSmokeObj__9CEffect3DP13CBaseModelObjUc(Effect207 *, Actor207 *, unsigned char);
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor207 *, MotionData207 *);
extern "C" void AttachHorse__9CHumanObjP9CHorseObj(Actor207 *, Actor207 *);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int, void *);
#endif
