typedef unsigned int U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"  /* PC: the scenes' engines as scene jobs */
#endif
struct Obj{char pad0[86];unsigned char visible;char pad1[5];virtual ~Obj();virtual void Update();virtual U*Render(U*,void*);virtual U*RenderAlpha(U*,void*);};
struct Array{Obj*data[4096];int count;int Count(){return count;}Obj*operator[](int i){return data[i];}};
struct Light{char pad[160];int type;};
extern void *_13CSceneManager$m_pSpriteManager,*_13CSceneManager$m_pTexManager;
extern Light *_13CSceneManager$m_pLightManager;
extern Obj *_10CBaseScene$m_pLocus,*_10CBaseScene$m_pEffect3D;
extern void *_10CBaseScene$m_pEffect2D;
extern Array _10CBaseScene$m_leaderArray,_10CBaseScene$m_horseArray,_10CBaseScene$m_soldierArray;
extern "C" void ParallelEngine(),PointEngine();
extern "C" U*RenderSceneSetup__13CSceneManagerPUi(void*,U*),*RenderShadow__10CBaseScenePUi(void*,U*);
extern "C" U*RenderBack__14CSpriteManagerPUiP15CTextureManager(void*,U*,void*),*RenderFront__14CSpriteManagerPUiP15CTextureManager(void*,U*,void*);
extern "C" U*AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(void*,U*,void*,unsigned char);
extern "C" U*RenderStage__2SRPUi(U*),*RenderObject__2SRPUi(U*),*DisableAlphaBlend__2PUPUi(U*);
static inline U*Engine(U*p,void(*engine)()){p[0]=0x50000000;p[1]=(U)engine;p+=2;return p;}
static inline U*End(U*p){p[0]=0x10000000;p[1]=0;p+=2;return p;}
extern "C" U*RenderScene__10CBaseScenePUi(void*s,U*p){p=RenderSceneSetup__13CSceneManagerPUi(s,p);p=RenderBack__14CSpriteManagerPUiP15CTextureManager(_13CSceneManager$m_pSpriteManager,p,_13CSceneManager$m_pTexManager);p=AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D,p,_13CSceneManager$m_pTexManager,0);p=RenderStage__2SRPUi(p);p=AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D,p,_13CSceneManager$m_pTexManager,1);p=RenderShadow__10CBaseScenePUi(s,p);p=RenderObject__2SRPUi(p);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
if(dw2_scene_on())p=dw2_scene_engine(p,_13CSceneManager$m_pLightManager->type==0?DW2_PARALLEL_ENGINE:DW2_POINT_ENGINE,1);
/* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
if(_13CSceneManager$m_pLightManager->type==0)p=Engine(p,ParallelEngine);else p=Engine(p,PointEngine);*p++=0;*p++=0;p=End(p);*p++=0x14000000;*p++=0;
#endif
p=DisableAlphaBlend__2PUPUi(p);
for(int i=0;i<_10CBaseScene$m_horseArray.Count();i++){Obj*o=_10CBaseScene$m_horseArray[i];if(o->visible)p=o->Render(p,_13CSceneManager$m_pTexManager);}
for(int i=0;i<_10CBaseScene$m_soldierArray.Count();i++){Obj*o=_10CBaseScene$m_soldierArray[i];if(o->visible)p=o->Render(p,_13CSceneManager$m_pTexManager);}
for(int i=0;i<_10CBaseScene$m_leaderArray.Count();i++){Obj*o=_10CBaseScene$m_leaderArray[i];if(o&&o->visible)p=o->Render(p,_13CSceneManager$m_pTexManager);}
p=AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D,p,_13CSceneManager$m_pTexManager,2);p=_10CBaseScene$m_pEffect3D->RenderAlpha(p,_13CSceneManager$m_pTexManager);p=_10CBaseScene$m_pLocus->RenderAlpha(p,_13CSceneManager$m_pTexManager);p=AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D,p,_13CSceneManager$m_pTexManager,3);return RenderFront__14CSpriteManagerPUiP15CTextureManager(_13CSceneManager$m_pSpriteManager,p,_13CSceneManager$m_pTexManager);}
