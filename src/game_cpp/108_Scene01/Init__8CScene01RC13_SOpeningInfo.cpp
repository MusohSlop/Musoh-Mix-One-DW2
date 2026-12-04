/* CScene01::Init(const _SOpeningInfo &) -- single-leader opening scene.
   wave6/big5: C++ structure recovery after the CScene02::Init draft (110_Scene02) layout and 129_Scene10. */
#include "ee_macros.h"
struct ModelHeader01{char pad0[16];int bones;};
struct MotionHeader01{char pad0[28];int frames;};
struct ModelData01{ModelHeader01*data;};
struct MotionData01{MotionHeader01*data;};
struct Motion01{MotionData01*data;int first,end,current;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj01{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[3];void*vtbl;void Visible(bool b){visible=b;}void SetDraw(bool b){draw=b;}};
#else
struct BaseObj01{char pad0[86];unsigned char visible,pad1,draw;char pad2[3];void*vtbl;void Visible(bool b){visible=b;}void SetDraw(bool b){draw=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Actor01:BaseObj01{char pad2[128];Actor01*parent;int bone;Motion01 motion;char pad3[48];ModelData01*model;int pad4;int active;char pad5[56];
#else
struct Actor01:BaseObj01{char pad2[128];Actor01*parent;int bone;Motion01 motion;char pad3[28];ModelData01*model;int pad4;int active;char pad5[32];
#endif
 void Attach(Actor01*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData01*p){model=p;}void Show(bool b){Visible(b);SetActive(b);}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth01{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12];int reset;};
#else
struct Cloth01{char pad[0x80b0];int reset;};
#endif
struct Human01:Actor01{Motion01 secondary;Actor01 weapon[2];int pad6;Cloth01*cloth[4];int count;
 void ResetCloth(){int n=count;for(int i=0;i<n;i++)cloth[i]->reset=1;}};
extern MotionData01 *_13CSceneManager$m_motionArray[515];
extern ModelData01 *_13CSceneManager$m_modelArray[515];
extern char _10CBaseScene$m_clothArray[16396];
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor01*,MotionData01*);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int,void*);
#define MOT(n) _13CSceneManager$m_motionArray[n]
#define MDL(n) _13CSceneManager$m_modelArray[n]
static __inline__ Actor01*Shown(Actor01*r){if(!r->visible)r=0;return r;}
static __inline__ bool IsSmall(Human01*a){return a->model->data->bones<33;}
static __inline__ void HideL(Human01*owner){Actor01*w=&owner->weapon[1];w->SetActive(false);w->Visible(false);}
static __inline__ void AttachR(Human01*owner,ModelData01*model,MotionData01*motion,int bone){
 if(model){Actor01*w=&owner->weapon[0];w->SetModel(model);SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else{Actor01*w=&owner->weapon[0];w->SetActive(false);w->Visible(false);w->Detach();}
}
static __inline__ void AttachL(Human01*owner,ModelData01*model,MotionData01*motion,int bone){
 if(model){Actor01*w=&owner->weapon[1];w->SetModel(model);SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else HideL(owner);
}
static __inline__ void Single(Human01*a,ModelData01*model,MotionData01*motion){
 AttachR(a,model,motion,IsSmall(a)?18:25);HideL(a);
}
static __inline__ void Left(Human01*a,ModelData01*model,MotionData01*motion){
 int bone=IsSmall(a)?16:23;
 Actor01*r=&a->weapon[0];r->Detach();r->Visible(false);r->SetActive(false);
 AttachL(a,model,motion,bone);
}
static __inline__ void Dual(Human01*a,ModelData01*mr,ModelData01*ml,MotionData01*wr,MotionData01*wl){
 bool small=IsSmall(a);int br=small?18:25,bl=!small?23:16;
 AttachR(a,mr,wr,br);AttachL(a,ml,wl,bl);
}
static __inline__ void Dual2(Human01*a,ModelData01*mr,ModelData01*ml,MotionData01*wr,MotionData01*wl){
 int bl=16,br=25;bool small=IsSmall(a);if(small)br=18;if(!small)bl=23;
 AttachR(a,mr,wr,br);AttachL(a,ml,wl,bl);
}
struct CMatrix{float m[4][4];};
struct PotPosition { float x,y,z; };
struct Pot {
 PotPosition rotation, pos;
};

struct Scene01Info{int leader,stage,time,weather;};
struct Info01{Scene01Info scene01;char pad[208-sizeof(Scene01Info)];int skip;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene01{void*unknown;Human01*actors[1];};
#else
struct Scene01{int unknown;Human01*actors[1];};
#endif
extern Human01 *_10CBaseScene$m_leaderArray[4099];
extern int _13CSceneManager$m_nCurrentTick,nMotionStop;
extern float g_fPI;
class CEffect3D;class CLightManager;class CCamera;class CLocus;
extern CEffect3D*_10CBaseScene$m_pEffect3D;
extern CLocus*_10CBaseScene$m_pLocus;
extern MotionData01*_10CBaseScene$m_pCameraMotion;
extern CLightManager*_13CSceneManager$m_pLightManager;
extern CCamera*_13CSceneManager$m_pCamera;
extern "C" int GetWeaponID__Fii(int,int),GetOppositeWeapon__Fi(int),GetWeaponType__Fii(int,int),rand(void);
extern "C" int CreateLocus__6CLocusiiP13CBaseModelObjii(CLocus*,int,int,Actor01*,int,int);
extern "C" void SetIndelible__9CEffect3DPfi(CEffect3D*,float*,int),InitStage__2SRi7OP_TIME10OP_WEATHERfb(int,int,int,float,bool);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(CLightManager*,CCamera*,int,int,int),Trace__FPCce(const char*,...);
extern "C" void SetParallelLight__13CSceneManager(Scene01*);
extern "C" int GetPotNum__2SRv(void);extern "C" Pot*GetPotPosition__2SRv(void);extern "C" float GetPotRotate__2SRv(void);
extern "C" void Unit__7CMatrix(CMatrix*),RotateX__7CMatrixf(CMatrix*,float),RotateY__7CMatrixf(CMatrix*,float),sceVu0ApplyMatrix(float*,CMatrix*,float*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void*,int,__SIZE_TYPE__);
#else
extern "C" void *memset(void*,int,unsigned int);
#endif

static __inline__ int Locus(int n,int w,Actor01*a){return CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus,n,w,Shown(a),0,1)?n+1:n;}
extern "C" void Init__8CScene01RC13_SOpeningInfo(Scene01*s,const Info01&opening){
 const Scene01Info&info=opening.scene01;
 int w,opp,locus;
 _13CSceneManager$m_nCurrentTick=0;
 nMotionStop=0;
 s->actors[0]=_10CBaseScene$m_leaderArray[info.leader];
 s->actors[0]->Visible(true);s->actors[0]->SetActive(true);
 s->actors[0]->ResetCloth();
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(0,_10CBaseScene$m_clothArray);
 s->actors[0]->SetDraw(true);
 w=GetWeaponID__Fii(info.leader,1);
 opp=GetOppositeWeapon__Fi(w);
 if(info.leader==13){
  SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],MOT(0));
  Left(s->actors[0],MDL(w),MOT(1));
  _10CBaseScene$m_pCameraMotion=MOT(2);
 }else{
  switch(GetWeaponType__Fii(w,0)){
  case 0:
   SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],MOT(17));
   Single(s->actors[0],MDL(w),MOT(18));
   _10CBaseScene$m_pCameraMotion=MOT(19);
   break;
  case 1:
   SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],MOT(11));
   Single(s->actors[0],MDL(w),MOT(12));
   _10CBaseScene$m_pCameraMotion=MOT(13);
   break;
  case 2:
   SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],MOT(14));
   Single(s->actors[0],MDL(w),MOT(15));
   _10CBaseScene$m_pCameraMotion=MOT(16);
   break;
  case 3:
   if(info.leader==4||info.leader==20){
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],MOT(3));
    Dual2(s->actors[0],MDL(w),MDL(opp),MOT(5),MOT(4));
    _10CBaseScene$m_pCameraMotion=MOT(6);
   }else{
    SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],MOT(7));
    Dual(s->actors[0],MDL(w),MDL(opp),MOT(9),MOT(8));
    _10CBaseScene$m_pCameraMotion=MOT(10);
   }
   break;
  }
 }
 locus=0;
 if(CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus,0,w,Shown(&s->actors[0]->weapon[0]),0,1))locus=1;
 Locus(locus,w,&s->actors[0]->weapon[1]);
 {float rot=0;
 if(!opening.skip){
  if(info.stage==61&&(info.leader==13||GetWeaponType__Fii(w,0)==0||GetWeaponType__Fii(w,0)==1))rot=0;
  else if(info.stage==55)rot=-g_fPI+(float)(rand()%3*2)*(g_fPI/9.0f);
  else rot=-g_fPI+(float)(rand()%9)*(g_fPI/9.0f);
 }
 InitStage__2SRi7OP_TIME10OP_WEATHERfb(info.stage,info.time,info.weather,rot,false);}
 if((unsigned)(info.time-2)<2){
  int n=GetPotNum__2SRv();
  if(n){
   Pot*p=GetPotPosition__2SRv();CMatrix m;
   Unit__7CMatrix(&m);RotateX__7CMatrixf(&m,g_fPI);RotateY__7CMatrixf(&m,GetPotRotate__2SRv());
   if (n > 0) {
    int remaining = n;
    float v[4] __attribute__((aligned(16)));
    float *pv = v;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __UINTPTR_TYPE__ positionAddress = reinterpret_cast<__UINTPTR_TYPE__>(p) + sizeof(p->rotation);
#else
    unsigned int positionAddress = reinterpret_cast<unsigned int>(p) + sizeof(p->rotation);
#endif
    do {
     const PotPosition *pos = reinterpret_cast<const PotPosition *>(positionAddress);
     memset(pv, 0, sizeof(v));
     v[3] = 1.0f;
     v[0] = pos->x;
     v[1] = pos->y;
     v[2] = pos->z;
     sceVu0ApplyMatrix(pv, &m, pv);
     v[1] = -180.0f;
     SetIndelible__9CEffect3DPfi(_10CBaseScene$m_pEffect3D, pv, 0);
     ++p;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
     positionAddress = reinterpret_cast<__UINTPTR_TYPE__>(p) + sizeof(p->rotation);
#else
     positionAddress = reinterpret_cast<unsigned int>(p) + sizeof(p->rotation);
#endif
    } while (--remaining);
   }
  }
 }
 SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,_13CSceneManager$m_pCamera,info.time,info.weather,1);
 SetParallelLight__13CSceneManager(s);
 Trace__FPCce("(Scene01::Init) ... OK\n");
}
