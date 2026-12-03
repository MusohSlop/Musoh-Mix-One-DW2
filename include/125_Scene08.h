#ifndef DW2_125_SCENE08_H
#define DW2_125_SCENE08_H
/* Scene08.cpp (opening cut scene 8). Layouts taken from the exact SetupCut5 unit (slot-D D586). */
struct ModelHeader251 { char pad0[16]; int bones; };
struct MotionHeader251 { char pad0[28]; int frames; };
struct ModelData251 { ModelHeader251 *data; };
struct MotionData251 { MotionHeader251 *data; };
struct Motion251 {
    MotionData251 *data;
    int first, end, current;
    void Assign(MotionData251 *m) { data = m; if (m) { int last = m->data->frames - 1; current = 0; first = 0; end = last; } }
};
struct BaseObj251 {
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
    char pad3[28];
    ModelData251 *model;
    int pad4;
    int active;
    char pad5[32];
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene251 { void *unknown; Human251 *actors[3]; Actor251 *others[12]; };
#else
struct Scene251 { int unknown; Human251 *actors[3]; Actor251 *others[12]; };
#endif

extern MotionData251 *_13CSceneManager$m_motionArray[515];
extern ModelData251 *_13CSceneManager$m_modelArray[515];
extern char _10CBaseScene$m_clothArray[16396];
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor251 *, MotionData251 *);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int, void *);
#endif
