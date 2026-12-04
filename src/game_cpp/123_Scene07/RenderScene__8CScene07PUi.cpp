/* Scene07.cpp: CScene07::RenderScene. Render loop as in the exact CScene06::RenderScene (slot-D D255). */
typedef unsigned int U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct Obj207r {
    char dw2_a0[0] __attribute__((aligned(16)));
#else
struct Obj207r {
#endif
    char pad0[86];
    unsigned char visible;
    char pad1[5];
    virtual ~Obj207r();
    virtual void Update();
    virtual U *Render(U *, void *);
    virtual U *RenderAlpha(U *, void *);
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Array207r { Obj207r *data[4096]; int count; void *pad[2]; };
#else
struct Array207r { Obj207r *data[4096]; int count; int pad[2]; };
#endif
struct Light207r { char pad[160]; int type; };
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene207r { void *unknown; void *actors[7]; void *soldiers[16]; int ticks[4]; int cut; };
#else
struct Scene207r { int unknown; void *actors[7]; void *soldiers[16]; int ticks[4]; int cut; };
#endif
extern void *_13CSceneManager$m_pSpriteManager, *_13CSceneManager$m_pTexManager;
extern Light207r *_13CSceneManager$m_pLightManager;
extern Obj207r *_10CBaseScene$m_pLocus, *_10CBaseScene$m_pEffect3D;
extern void *_10CBaseScene$m_pEffect2D;
extern Array207r _10CBaseScene$m_horseArray, _10CBaseScene$m_soldierArray, _10CBaseScene$m_leaderArray;
extern "C" void ParallelEngine(), PointEngine();
extern "C" U *RenderSceneSetup__13CSceneManagerPUi(void *, U *);
extern "C" U *RenderBack__14CSpriteManagerPUiP15CTextureManager(void *, U *, void *);
extern "C" U *RenderFront__14CSpriteManagerPUiP15CTextureManager(void *, U *, void *);
extern "C" U *RenderFloor__2SRPUi(U *), *RenderStage__2SRPUi(U *), *RenderObject__2SRPUi(U *);
extern "C" U *RenderShadow__10CBaseScenePUi(void *, U *);
extern "C" U *DisableAlphaBlend__2PUPUi(U *);
extern "C" U *AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(void *, U *, void *, unsigned char);
extern "C" U *SetFrameBuffGSReg__9CEffect2DPUi(void *, U *), *ResetFrameBuffGSReg__9CEffect2DPUi(void *, U *);
extern "C" U *AddNormalSpr__9CEffect2DPUiPUci(void *, U *, unsigned char *, int);
static inline U *Engine207(U *p, void (*engine)()) { p[0] = 0x50000000; p[1] = (U)engine; p += 2; return p; }
static inline U *End207(U *p) { p[0] = 0x10000000; p[1] = 0; p += 2; return p; }

extern "C" U *RenderScene__8CScene07PUi(Scene207r *s, U *p)
{
    p = RenderSceneSetup__13CSceneManagerPUi(s, p);
    p = RenderBack__14CSpriteManagerPUiP15CTextureManager(_13CSceneManager$m_pSpriteManager, p, _13CSceneManager$m_pTexManager);
    if (s->cut < 2)
        p = RenderFloor__2SRPUi(p);
    p = AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D, p, _13CSceneManager$m_pTexManager, 0);
    p = RenderStage__2SRPUi(p);
    p = AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D, p, _13CSceneManager$m_pTexManager, 1);
    p = RenderShadow__10CBaseScenePUi(s, p);
    p = RenderObject__2SRPUi(p);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    if (dw2_scene_on())                /* PC: the engine as a scene job */
        p = dw2_scene_engine(p, _13CSceneManager$m_pLightManager->type == 0 ? DW2_PARALLEL_ENGINE : DW2_POINT_ENGINE, 1);
    /* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
    if (_13CSceneManager$m_pLightManager->type == 0)
        p = Engine207(p, ParallelEngine);
    else
        p = Engine207(p, PointEngine);
    *p++ = 0;
    *p++ = 0;
    p = End207(p);
    *p++ = 0x14000000;
    *p++ = 0;
#endif
    p = DisableAlphaBlend__2PUPUi(p);
    for (int i = 0; i < _10CBaseScene$m_horseArray.count; i++) {
        Obj207r *o = _10CBaseScene$m_horseArray.data[i];
        if (o->visible)
            p = o->Render(p, _13CSceneManager$m_pTexManager);
    }
    for (int i = 0; i < _10CBaseScene$m_soldierArray.count; i++) {
        Obj207r *o = _10CBaseScene$m_soldierArray.data[i];
        if (o->visible)
            p = o->Render(p, _13CSceneManager$m_pTexManager);
    }
    for (int i = 0; i < _10CBaseScene$m_leaderArray.count; i++) {
        Obj207r *o = _10CBaseScene$m_leaderArray.data[i];
        if (o && o->visible)
            p = o->Render(p, _13CSceneManager$m_pTexManager);
    }
    p = AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D, p, _13CSceneManager$m_pTexManager, 2);
    p = _10CBaseScene$m_pEffect3D->RenderAlpha(p, _13CSceneManager$m_pTexManager);
    p = _10CBaseScene$m_pLocus->RenderAlpha(p, _13CSceneManager$m_pTexManager);
    if (s->cut < 2) {
        unsigned char color[4] = { 0xff, 0x80, 0x80, 0x20 };
        p = SetFrameBuffGSReg__9CEffect2DPUi(_10CBaseScene$m_pEffect2D, p);
        p = AddNormalSpr__9CEffect2DPUiPUci(_10CBaseScene$m_pEffect2D, p, color, 0);
        p = ResetFrameBuffGSReg__9CEffect2DPUi(_10CBaseScene$m_pEffect2D, p);
    }
    p = AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D, p, _13CSceneManager$m_pTexManager, 3);
    return RenderFront__14CSpriteManagerPUiP15CTextureManager(_13CSceneManager$m_pSpriteManager, p, _13CSceneManager$m_pTexManager);
}
