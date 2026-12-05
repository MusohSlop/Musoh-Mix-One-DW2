#include "region.h"
#if DW2_PAL
#define S10_FADE 25
#define S10_FB 9
#else
#define S10_FADE 30
#define S10_FB 10
#endif
struct Header251{char pad0[16];int bones;char pad1[8];int frames;};
struct Data251{Header251*data;};
struct Motion251{Data251*data;int first,end,current;void Assign(Data251*m){data=m;if(m){int last=m->data->frames-1;current=0;first=0;end=last;}}};
struct Actor251;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Actor251{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[151];Actor251*parent;int bone;Motion251 motion;char pad3[48];Data251*model;int pad4;bool active;char pad5[56];void Visible(bool b){visible=b;}void Active(bool b){active=b;}void Enable(bool b){draw=b;active=b;}};
#else
struct Actor251{char pad0[86];unsigned char visible,pad1,draw;char pad2[135];Actor251*parent;int bone;Motion251 motion;char pad3[28];Data251*model;int pad4;bool active;char pad5[32];void Visible(bool b){visible=b;}void Active(bool b){active=b;}void Enable(bool b){draw=b;active=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the cloth at its x86-64 offsets, as the other scenes have it */
struct Cloth251{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12];bool reset;};
#else
struct Cloth251{char pad[0x80b0];bool reset;};
#endif
struct Human251:Actor251{Motion251 secondary;Actor251 weapon[2];int pad6;Cloth251*cloth[4];int count;void ResetCloth(){int n=count;if(n>0){Cloth251**p=cloth;do{(*p++)->reset=true;}while(--n);}}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene251{void*unknown;Human251*actors[3];int cut;int ticks[3];};
#else
struct Scene251{int unknown;Human251*actors[3];int cut;int ticks[3];};
#endif
extern Data251 *_13CSceneManager$m_motionArray[515],*_13CSceneManager$m_modelArray[515];
extern char _10CBaseScene$m_clothArray[16396];
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor251*,Data251*);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int,void*);
static __inline__ void Attach251(Human251*owner,Data251*model,Data251*motion,int bone){
 Actor251*w=&owner->weapon[0];
 if(model){w->model=model;SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->bone=bone;w->visible=1;w->active=true;w->parent=owner;}
 else{w->parent=0;w->active=false;w->visible=0;}
}
struct Obj286{char pad[92];virtual ~Obj286();virtual void Update();};
extern Obj286 *_10CBaseScene$m_pLocus,*_10CBaseScene$m_pEffect2D,*_10CBaseScene$m_pEffect3D;
extern int _13CSceneManager$m_nCurrentTick,_nScaleNum,wait286;
extern "C" void ResetLocus__6CLocusi(Obj286*,int),SetFade__9CEffect2Di(Obj286*,int),SetScaleNum__9CEffect2Di(Obj286*,int),SetFrameBuffEffectInfo__9CEffect2DUcUci(Obj286*,unsigned char,unsigned char,int);
extern "C" int Update__10CBaseScene(Scene251*);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(Scene251*,Data251*,int);
extern "C" int Update__8CScene10(Scene251*s){
 if(_13CSceneManager$m_nCurrentTick==1||_13CSceneManager$m_nCurrentTick-s->ticks[s->cut]==1){for(int i=0;i<6;i++)ResetLocus__6CLocusi(_10CBaseScene$m_pLocus,i);}
 else _10CBaseScene$m_pLocus->Update();
 if(_13CSceneManager$m_nCurrentTick==s->ticks[s->cut]){
  s->cut++;
  switch(s->cut){
   case 1:s->actors[0]->Visible(false);s->actors[0]->Active(false);s->actors[1]->Visible(true);s->actors[1]->Active(true);s->actors[0]->ResetCloth();s->actors[1]->ResetCloth();InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(24,_10CBaseScene$m_clothArray);break;
   case 2:s->actors[1]->Visible(false);s->actors[1]->Active(false);s->actors[2]->Visible(true);s->actors[2]->Active(true);s->actors[1]->ResetCloth();s->actors[2]->ResetCloth();InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(25,_10CBaseScene$m_clothArray);break;
  }
  _13CSceneManager$m_nCurrentTick=0;
 }
 if(s->cut==2&&_13CSceneManager$m_nCurrentTick==S10_FADE)SetFade__9CEffect2Di(_10CBaseScene$m_pEffect2D,1);
 if(s->cut==2&&_13CSceneManager$m_nCurrentTick==S10_FB)SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D,3,2,1);
 if(_13CSceneManager$m_nCurrentTick>S10_FADE){SetScaleNum__9CEffect2Di(_10CBaseScene$m_pEffect2D,_nScaleNum);if(_13CSceneManager$m_nCurrentTick%10==0)_nScaleNum++;}
 Update__10CBaseScene(s);
 Data251*motion;
 switch(s->cut){case 0:motion=_13CSceneManager$m_motionArray[264];break;case 1:motion=_13CSceneManager$m_motionArray[267];break;default:motion=_13CSceneManager$m_motionArray[308];break;}
 SetCameraMotion__13CSceneManagerP11CMotionDatai(s,motion,_13CSceneManager$m_nCurrentTick);
 _10CBaseScene$m_pEffect3D->Update();_10CBaseScene$m_pEffect2D->Update();_13CSceneManager$m_nCurrentTick++;
 if(s->cut==2&&motion->data->frames==_13CSceneManager$m_nCurrentTick){
  wait286++;if(wait286<120){_13CSceneManager$m_nCurrentTick--;s->actors[2]->Active(false);return 1;}
  wait286=0;return 0;
 }
 return 1;
}
