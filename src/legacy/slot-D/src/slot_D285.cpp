typedef unsigned int U;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"  /* PC: the scenes' engines as scene jobs */
#endif
struct Obj253{char pad0[86];unsigned char visible;char pad1[5];virtual ~Obj253();virtual void Update();virtual U*Render(U*,void*);virtual U*RenderAlpha(U*,void*);};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Array253{Obj253*data[4096];int count;void*pad[2];};
#else
struct Array253{Obj253*data[4096];int count;int pad[2];};
#endif
struct Light253{char pad[160];int type;};
extern void *_13CSceneManager$m_pSpriteManager,*_13CSceneManager$m_pTexManager;
extern Light253 *_13CSceneManager$m_pLightManager;
extern Obj253 *_10CBaseScene$m_pLocus,*_10CBaseScene$m_pEffect3D;
extern void *_10CBaseScene$m_pEffect2D;
extern Array253 _10CBaseScene$m_leaderArray;
extern unsigned char _vFadeColor[4];
extern "C" void ParallelEngine(),PointEngine();
extern "C" U*RenderSceneSetup__13CSceneManagerPUi(void*,U*);
extern "C" U*RenderBack__14CSpriteManagerPUiP15CTextureManager(void*,U*,void*);
extern "C" U*RenderFront__14CSpriteManagerPUiP15CTextureManager(void*,U*,void*);
extern "C" U*AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(void*,U*,void*,unsigned char);
extern "C" U*SetFrameBuffGSReg__9CEffect2DPUi(void*,U*),*ResetFrameBuffGSReg__9CEffect2DPUi(void*,U*);
extern "C" U*AddNormalSpr__9CEffect2DPUiPUci(void*,U*,unsigned char*,int);
static inline U*Engine253(U*p,void(*engine)()){p[0]=0x50000000;p[1]=(U)engine;p+=2;return p;}
static inline U*End253(U*p){p[0]=0x10000000;p[1]=0;p+=2;return p;}
struct Scene256{char pad[112];int cut;};
struct Color256{unsigned char rgba[4];};
extern Array253 _10CBaseScene$m_horseArray,_10CBaseScene$m_soldierArray;
extern Obj253 *_10CBaseScene$m_clothArray[4099];
extern "C" U*RenderFloor__2SRPUi(U*),*RenderStage__2SRPUi(U*),*RenderObject__2SRPUi(U*),*DisableAlphaBlend__2PUPUi(U*);
extern "C" U*RenderShadow__10CBaseScenePUi(void*,U*);
extern "C" U*RenderScene__8CScene09PUi(Scene256*s,U*p){
 p=RenderSceneSetup__13CSceneManagerPUi(s,p);
 p=RenderBack__14CSpriteManagerPUiP15CTextureManager(_13CSceneManager$m_pSpriteManager,p,_13CSceneManager$m_pTexManager);
 p=AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D,p,_13CSceneManager$m_pTexManager,0);
 p=RenderStage__2SRPUi(p);
 p=AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D,p,_13CSceneManager$m_pTexManager,1);
 p=RenderShadow__10CBaseScenePUi(s,p);p=RenderObject__2SRPUi(p);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 if(dw2_scene_on())p=dw2_scene_engine(p,_13CSceneManager$m_pLightManager->type==0?DW2_PARALLEL_ENGINE:DW2_POINT_ENGINE,1);
/* PC: without the scene natives (DW2_NATIVE without models) nothing draws: no packet path since Step 6 */
#else
 if(_13CSceneManager$m_pLightManager->type==0)p=Engine253(p,ParallelEngine);else p=Engine253(p,PointEngine);
 *p++=0;*p++=0;p=End253(p);*p++=0x14000000;*p++=0;
#endif
 p=_10CBaseScene$m_clothArray[0]->RenderAlpha(p,_13CSceneManager$m_pTexManager);
 p=SetFrameBuffGSReg__9CEffect2DPUi(_10CBaseScene$m_pEffect2D,p);
 p=AddNormalSpr__9CEffect2DPUiPUci(_10CBaseScene$m_pEffect2D,p,_vFadeColor,0);
 p=ResetFrameBuffGSReg__9CEffect2DPUi(_10CBaseScene$m_pEffect2D,p);
 p=DisableAlphaBlend__2PUPUi(p);
 for(int i=0;i<_10CBaseScene$m_horseArray.count;i++){
  Obj253*o=_10CBaseScene$m_horseArray.data[i];if(o->visible)p=o->Render(p,_13CSceneManager$m_pTexManager);
 }
 for(int i=0;i<_10CBaseScene$m_soldierArray.count;i++){
  Obj253*o=_10CBaseScene$m_soldierArray.data[i];if(o->visible)p=o->Render(p,_13CSceneManager$m_pTexManager);
 }
 for(int i=0;i<_10CBaseScene$m_leaderArray.count;i++){
  Obj253*o=_10CBaseScene$m_leaderArray.data[i];if(o&&o->visible)p=o->Render(p,_13CSceneManager$m_pTexManager);
 }
 p=_10CBaseScene$m_clothArray[0]->RenderAlpha(p,_13CSceneManager$m_pTexManager);
 p=AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D,p,_13CSceneManager$m_pTexManager,2);
 p=_10CBaseScene$m_pEffect3D->RenderAlpha(p,_13CSceneManager$m_pTexManager);
 p=_10CBaseScene$m_pLocus->RenderAlpha(p,_13CSceneManager$m_pTexManager);
 p=AddChunkFrameBuffSpr__9CEffect2DPUiP15CTextureManagerUc(_10CBaseScene$m_pEffect2D,p,_13CSceneManager$m_pTexManager,3);
 return RenderFront__14CSpriteManagerPUiP15CTextureManager(_13CSceneManager$m_pSpriteManager,p,_13CSceneManager$m_pTexManager);
}
