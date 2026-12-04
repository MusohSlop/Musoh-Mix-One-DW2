/* CBaseScene::RenderShadow(unsigned int *) (0x2c81d8). Written from the asm (wave6/big2c). */
typedef unsigned int U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif
extern "C" {
void Unit__7CVector(void *);
float sqrtf(float);
void sceVu0DropShadowMatrix(float m[4][4], float *lp, float a, float b, float c, int mode);
U *SetupShadow__2PUPUi(U *);
extern char ShadowEngine[];
}
extern float ALPHA_RSQRT3;
class CVector {
public:
    float x, y, z, w;
    CVector() { Unit__7CVector(this); }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
} __attribute__((aligned(16)));
struct CLightManager {
    CVector direction[3];       /* 0x00 */
    CVector position;           /* 0x30 */
    CVector color[3];           /* 0x40 */
    char pad70[0x30];
    int type;                   /* 0xa0 */
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct CShadowObj {
    char dw2_a0[0] __attribute__((aligned(16)));
#else
struct CShadowObj {
#endif
    char pad0[88];
    unsigned char visible;      /* 0x58 */
    char pad59[3];
    virtual ~CShadowObj();
    virtual void Update();
    virtual U *Render(U *, void *);
    virtual U *RenderAlpha(U *, void *);
    virtual U *RenderShadow(U *, float (*)[4]);
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct ShadowArray { CShadowObj *data[4096]; int count; void *pad[2]; };
#else
struct ShadowArray { CShadowObj *data[4096]; int count; int pad[2]; };
#endif
static inline U *Engine(U *p, char *engine) { p[0] = 0x50000001; p[1] = (U)engine; p += 2; return p; }
static inline U *End(U *p) { p[0] = 0x10000000; p[1] = 0; p += 2; return p; }
extern CLightManager *_13CSceneManager$m_pLightManager;
extern ShadowArray _10CBaseScene$m_horseArray, _10CBaseScene$m_soldierArray, _10CBaseScene$m_leaderArray;

extern "C" U *RenderShadow__10CBaseScenePUi(void *self, U *p)
{
    CVector light;
    float matrix[4][4];
    CLightManager *manager = _13CSceneManager$m_pLightManager;

    if (manager->type == 1) {
        light = manager->position;
    } else {
        light.x = -manager->direction[0].x;
        light.y = -manager->direction[1].x;
        light.z = -manager->direction[2].x;
    }
    sceVu0DropShadowMatrix(matrix, &light.x, 0.0f, 100.0f, 0.0f, _13CSceneManager$m_pLightManager->type == 1);
    CVector color;
    color.x = _13CSceneManager$m_pLightManager->color[2].x;
    color.y = _13CSceneManager$m_pLightManager->color[2].y;
    color.z = _13CSceneManager$m_pLightManager->color[2].z;
    unsigned char alpha = (unsigned int)(color.Length() * ALPHA_RSQRT3);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on()) {              /* PC: the engine, the alpha (qw 15, S-8) and the MSCAL 0 as scene jobs */
        p = dw2_scene_engine(p, DW2_SHADOW_ENGINE, 0);
        p = dw2_scene_word(p, 15, (unsigned int)(int)(signed char)(alpha >> 1));
        p = dw2_scene_start(p, 0);
    }
    /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
    p = Engine(p, ShadowEngine);
    *p++ = 0x10000000;
    *p++ = 0x6201000f;
    *p++ = alpha >> 1;
    *p++ = 0;
    *p++ = 0;
    *p++ = 0;
    p = End(p);
    *p++ = 0x14000000;
    *p++ = 0;
#endif
    p = SetupShadow__2PUPUi(p);
    for (int i = 0; i < _10CBaseScene$m_leaderArray.count; i++) {
        CShadowObj *o = _10CBaseScene$m_leaderArray.data[i];
        if (o && o->visible)
            p = o->RenderShadow(p, matrix);
    }
    for (int i = 0; i < _10CBaseScene$m_soldierArray.count; i++) {
        CShadowObj *o = _10CBaseScene$m_soldierArray.data[i];
        if (o->visible)
            p = o->RenderShadow(p, matrix);
    }
    for (int i = 0; i < _10CBaseScene$m_horseArray.count; i++) {
        CShadowObj *o = _10CBaseScene$m_horseArray.data[i];
        if (o->visible)
            p = o->RenderShadow(p, matrix);
    }
    return p;
}
