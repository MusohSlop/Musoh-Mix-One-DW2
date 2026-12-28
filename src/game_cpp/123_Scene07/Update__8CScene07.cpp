#include "region.h"
/* EU (SLES_500.57): 50 Hz, the cut-3 change ticks and the gray/flash ticks are scaled (about x5/6). */
#if DW2_PAL
#define SC07_TIME0 50
#define SC07_TIME1 133
#define SC07_TIME2 216
#define SC07_TIME3 253
#define SC07_GRAY_TICK 75
#define SC07_FLASH_TICK 56
#elif DW2_REGION >= DW2_REGION_US
#define SC07_TIME0 60
#define SC07_TIME1 159
#define SC07_TIME2 258
#define SC07_TIME3 303
#define SC07_GRAY_TICK 90
#define SC07_FLASH_TICK 66
#else
#define SC07_TIME0 60
#define SC07_TIME1 159
#define SC07_TIME2 258
#define SC07_TIME3 303
#define SC07_GRAY_TICK 90
#define SC07_FLASH_TICK 66
#endif
struct Obj266{char pad0[86];unsigned char visible,pad1,draw;char pad2[3];virtual ~Obj266();virtual void Update();void Visible(bool b){visible=b;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor's active flag (CBaseModelObj) at 0x154, as legacy slot_D273 has it */
struct Actor266{char pad0[86];unsigned char visible,pad1,draw;char pad3[251];bool active;void Visible(bool b){visible=b;}void Enable(bool b){active=b;draw=b;}};
#else
struct Actor266{char pad0[86];unsigned char visible,pad1,draw;char pad3[195];bool active;void Visible(bool b){visible=b;}void Enable(bool b){active=b;draw=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene266{void*unknown;Actor266*actors[7];Actor266*soldiers[16];int ticks[4];int cut;};
#else
struct Scene266{int unknown;Actor266*actors[7];Actor266*soldiers[16];int ticks[4];int cut;};
#endif
struct Header266{char pad[28];int frames;};struct Motion266{Header266*data;};
extern Obj266 *_10CBaseScene$m_pEffect3D,*_10CBaseScene$m_pEffect2D;
extern Obj266 *_10CBaseScene$m_horseArray[4099];
extern Motion266 *_13CSceneManager$m_motionArray[515];
extern int _13CSceneManager$m_nCurrentTick,bGrayStart,nMaxSoldier;
extern "C" int Update__10CBaseScene(Scene266*);
extern "C" void SetupCut2__8CScene07(Scene266*),SetupCut3__8CScene07(Scene266*),SetupCut4__8CScene07(Scene266*),Cut3Change__8CScene07i(Scene266*,int);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(Scene266*,Motion266*,int);
extern "C" void SetFrameBuffEffectInfo__9CEffect2DUcUci(Obj266*,unsigned char,unsigned char,int),SetFlash__9CEffect2D(Obj266*),SetLoadColor__9CEffect2DUcUcUcUc(Obj266*,unsigned char,unsigned char,unsigned char,unsigned char),UpdateFloor__2SRv();
extern "C" int Update__8CScene07(Scene266*s){
 int times[4]={SC07_TIME0,SC07_TIME1,SC07_TIME2,SC07_TIME3};
 if(_13CSceneManager$m_nCurrentTick==s->ticks[s->cut]){
  s->cut++;switch(s->cut){case 1:SetupCut2__8CScene07(s);break;case 2:SetupCut3__8CScene07(s);break;case 3:SetupCut4__8CScene07(s);break;}
  _13CSceneManager$m_nCurrentTick=0;
 }
 if(s->cut==2)for(int i=0;i<4;i++)if(_13CSceneManager$m_nCurrentTick==times[i])Cut3Change__8CScene07i(s,i);
 Update__10CBaseScene(s);int i;
 if(s->cut==2&&_13CSceneManager$m_nCurrentTick<times[0])for(i=1;i<33;i++)_10CBaseScene$m_horseArray[i]->Update();
 Motion266*motion;
 switch(s->cut){case 0:motion=_13CSceneManager$m_motionArray[141];break;case 1:motion=_13CSceneManager$m_motionArray[142];break;case 2:motion=_13CSceneManager$m_motionArray[175];break;default:motion=_13CSceneManager$m_motionArray[178];break;}
 SetCameraMotion__13CSceneManagerP11CMotionDatai(s,motion,_13CSceneManager$m_nCurrentTick);
 _10CBaseScene$m_pEffect3D->Update();
 if(s->cut==3){
  if(_13CSceneManager$m_nCurrentTick==SC07_GRAY_TICK){bGrayStart=1;
   for(i=0;i<7;i++){s->actors[i]->Visible(false);s->actors[i]->Enable(false);}
   for(i=0;i<nMaxSoldier;i++){s->soldiers[i]->Visible(false);s->soldiers[i]->Enable(false);}
  }
  if(_13CSceneManager$m_nCurrentTick==SC07_FLASH_TICK){SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D,3,3,1);SetFlash__9CEffect2D(_10CBaseScene$m_pEffect2D);}
  else if(_13CSceneManager$m_nCurrentTick>SC07_FLASH_TICK){SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D,3,4,1);SetLoadColor__9CEffect2DUcUcUcUc(_10CBaseScene$m_pEffect2D,128,128,128,110);}
 }
 if(s->cut<2)UpdateFloor__2SRv();
 _10CBaseScene$m_pEffect2D->Update();_13CSceneManager$m_nCurrentTick++;
 if(s->cut==3&&motion->data->frames==_13CSceneManager$m_nCurrentTick)return 0;return 1;
}
