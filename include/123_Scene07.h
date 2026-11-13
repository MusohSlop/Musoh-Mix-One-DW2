#ifndef DW2_123_SCENE07_H
#define DW2_123_SCENE07_H
/* Scene07.cpp (opening cut scene 7). Layouts from the exact Scene07 units (slot-D D258, D273)
   and the Scene08 cut setups. */
struct ModelHeader207 { char pad0[16]; int bones; };
struct MotionHeader207 { char pad0[28]; int frames; };
struct ModelData207 { ModelHeader207 *data; };
struct MotionData207 { MotionHeader207 *data; };
struct Motion207 {
    MotionData207 *data;
    int first, end, current;
    void Current(int n) { current = n; }
    void Assign(MotionData207 *m) { data = m; current = 0; first = 0; end = m->data->frames - 1; }
};
struct Cloth207 { char pad[0x80b0]; bool reset; };
struct Actor207 {
    char pad0[86];
    unsigned char visible, pad1, draw;
    char pad2[3];
    void *vtbl;
    char pad3[128];
    Actor207 *parent;           /* 0xe0 */
    int bone;                   /* 0xe4 */
    Motion207 motion;           /* 0xe8 */
    char pad4[28];
    ModelData207 *model;        /* 0x114 */
    int pad5;
    bool active;                /* 0x11c */
    char pad6[32];
    void Visible(bool b) { visible = b; }
    void Enable(bool b) { active = b; draw = b; }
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
    void ResetCloth() { int n = count; if (n > 0) { Cloth207 **p = cloth; do { (*p++)->reset = true; } while (--n); } }
};
struct Scene207 { int unknown; Human207 *actors[7]; Human207 *soldiers[16]; int ticks[4]; int cut; };

struct Effect207;
extern Effect207 *_10CBaseScene$m_pEffect3D, *_10CBaseScene$m_pEffect2D;
extern Horse207 *_10CBaseScene$m_horseArray[4099];
extern Cloth207 *_10CBaseScene$m_clothArray[4099];
extern MotionData207 *_13CSceneManager$m_motionArray[515];
extern ModelData207 *_13CSceneManager$m_modelArray[515];
extern int _13CSceneManager$m_nCurrentTick, nMaxSoldier;
extern "C" void ClearSmoke__9CEffect3D(Effect207 *);
extern "C" void SetSmokeAutoMove__9CEffect3DUc(Effect207 *, unsigned char);
extern "C" void ClearFrameBuffEffect__9CEffect2D(Effect207 *);
extern "C" void SetSmokeObj__9CEffect3DP13CBaseModelObjUc(Effect207 *, Actor207 *, unsigned char);
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor207 *, MotionData207 *);
extern "C" void AttachHorse__9CHumanObjP9CHorseObj(Actor207 *, Actor207 *);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int, void *);
#endif
