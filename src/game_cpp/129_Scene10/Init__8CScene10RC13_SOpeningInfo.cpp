/* CScene10::Init(const _SOpeningInfo &) -- native three-leader opening scene. */
struct ModelHeader10{char pad0[16];int bones;};
struct MotionHeader10{char pad0[28];int frames;};
union ModelData10{ModelHeader10*data;};
union MotionData10{MotionHeader10*data;};
struct Motion10{MotionData10*data;int first,end,current;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj10{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[3];void*vtbl;void Visible(bool b){visible=b;}void SetDraw(bool b){draw=b;}};
#else
struct BaseObj10{char pad0[86];unsigned char visible,pad1,draw;char pad2[3];void*vtbl;void Visible(bool b){visible=b;}void SetDraw(bool b){draw=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Actor10:BaseObj10{char pad2[128];Actor10*parent;int bone;Motion10 motion;char pad3[48];ModelData10*model;int pad4;int active;char pad5[56];
#else
struct Actor10:BaseObj10{char pad2[128];Actor10*parent;int bone;Motion10 motion;char pad3[28];ModelData10*model;int pad4;int active;char pad5[32];
#endif
 void Attach(Actor10*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData10*p){model=p;}void Show(bool b){Visible(b);SetActive(b);}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth10{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12];int reset;};
#else
struct Cloth10{char pad[0x80b0];int reset;};
#endif
struct Human10:Actor10{Motion10 secondary;Actor10 weapon[2];int pad6;Cloth10*cloth[4];int count;
 void ResetCloth(){int n=count;for(int i=0;i<n;i++)cloth[i]->reset=1;}};
extern MotionData10 *_13CSceneManager$m_motionArray[515];
extern ModelData10 *_13CSceneManager$m_modelArray[515];
extern char _10CBaseScene$m_clothArray[16396];
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor10*,MotionData10*);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int,void*);
#define MOT(n) _13CSceneManager$m_motionArray[n]
#define MDL(n) _13CSceneManager$m_modelArray[n]
static __inline__ Actor10*Shown(Actor10*r){if(!r->visible)r=0;return r;}
static __inline__ bool IsSmall(Human10*a){return a->model->data->bones<33;}
static __inline__ void HideL(Human10*owner){Actor10*w=&owner->weapon[1];w->SetActive(false);w->Visible(false);}
static __inline__ void AttachR(Human10*owner,ModelData10*model,MotionData10*motion,int bone){
 if(model){Actor10*w=&owner->weapon[0];w->SetModel(model);SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else{Actor10*w=&owner->weapon[0];w->SetActive(false);w->Visible(false);w->Detach();}
}
static __inline__ void AttachL(Human10*owner,ModelData10*model,MotionData10*motion,int bone){
 if(model){Actor10*w=&owner->weapon[1];w->SetModel(model);SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else HideL(owner);
}
static __inline__ void Single(Human10*a,ModelData10*model,MotionData10*motion){
 AttachR(a,model,motion,IsSmall(a)?18:25);HideL(a);
}
static __inline__ void Left(Human10*a,ModelData10*model,MotionData10*motion){
 int bone=IsSmall(a)?16:23;
 Actor10*r=&a->weapon[0];r->SetActive(false);r->Visible(false);r->Detach();
 AttachL(a,model,motion,bone);
}
static __inline__ void Dual(Human10*a,ModelData10*mr,ModelData10*ml,MotionData10*wr,MotionData10*wl){
 bool small=IsSmall(a);int br=small?18:25,bl=!small?23:16;
 AttachR(a,mr,wr,br);AttachL(a,ml,wl,bl);
}
struct CMatrix{float m[4][4];void Unit();void RotateX(float);void RotateY(float);CMatrix(){Unit();}};
struct PotPosition { float x,y,z; };
struct Pot {
 PotPosition rotation, pos;
};

struct Scene10Info{int leader[3],stage,time,weather;};
struct _SOpeningInfo{char pad[184];Scene10Info scene10;char pad2[208-184-sizeof(Scene10Info)];int skip;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CScene10 { public: void *unknown;Human10*actors[3];int step;int frames[3];void Init(const _SOpeningInfo&); };
#else
class CScene10 { public: int unknown;Human10*actors[3];int step;int frames[3];void Init(const _SOpeningInfo&); };
#endif
extern Human10 *_10CBaseScene$m_leaderArray[4099];
extern int _13CSceneManager$m_nCurrentTick,_nScaleNum;
extern float g_fPI;
class CEffect3D;class CLightManager;class CCamera;class CLocus;
extern CEffect3D*_10CBaseScene$m_pEffect3D;
extern CLocus*_10CBaseScene$m_pLocus;
extern CLightManager*_13CSceneManager$m_pLightManager;
extern CCamera*_13CSceneManager$m_pCamera;
extern "C" int GetWeaponID__Fii(int,int),GetOppositeWeapon__Fi(int),GetWeaponType__Fii(int,int),rand(void);
extern "C" int CreateLocus__6CLocusiiP13CBaseModelObjii(CLocus*,int,int,Actor10*,int,int);
extern "C" void SetIndelible__9CEffect3DPfi(CEffect3D*,float*,int),InitStage__2SRi7OP_TIME10OP_WEATHERfb(int,int,int,float,bool);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(CLightManager*,CCamera*,int,int,int),Trace__FPCce(const char*,...);
extern "C" void SetParallelLight__13CSceneManager(CScene10*);
extern "C" int GetPotNum__2SRv(void);extern "C" Pot*GetPotPosition__2SRv(void);extern "C" float GetPotRotate__2SRv(void);
extern "C" void sceVu0ApplyMatrix(float*,CMatrix*,float*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void*,int,__SIZE_TYPE__);
#else
extern "C" void *memset(void*,int,unsigned int);
#endif
#define SINGLE(i,am,wm) \
 SetMotion__13CBaseModelObjP11CMotionData(s->actors[i],MOT(am)); \
 Single(s->actors[i],MDL(w[i]),MOT(wm));
#define LEFT(i,am,wm) \
 SetMotion__13CBaseModelObjP11CMotionData(s->actors[i],MOT(am)); \
 Left(s->actors[i],MDL(w[i]),MOT(wm));
#define DUAL(i,am,wl,wr) \
 SetMotion__13CBaseModelObjP11CMotionData(s->actors[i],MOT(am)); \
 Dual(s->actors[i],MDL(w[i]),MDL(opp),MOT(wr),MOT(wl));

void CScene10::Init(const _SOpeningInfo&opening){
 CScene10*s=this;
 const Scene10Info&info=opening.scene10;
 int w[3];int i,opp;
 Human10**actors=s->actors;
 _13CSceneManager$m_nCurrentTick=0;
 for(i=0;i<3;i++){
  w[i]=GetWeaponID__Fii(info.leader[i],10);
  s->actors[i]=_10CBaseScene$m_leaderArray[info.leader[i]];
  s->actors[i]->Visible(i==0);s->actors[i]->SetActive(i==0);
  s->actors[i]->ResetCloth();
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
  /* PC (64-bit): the actor pointers are 8 bytes apart */
  (*(Human10**)((char*)actors+(i<<3)))->SetDraw(true);
#else
  (*(Human10**)((char*)actors+(i<<2)))->SetDraw(true);
#endif
 }
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(23,_10CBaseScene$m_clothArray);
 if(info.leader[0]==13){
  LEFT(0,313,317)
 }else{
  opp=GetOppositeWeapon__Fi(w[0]);
  switch(GetWeaponType__Fii(info.leader[0],10)){
  case 0:case 1:SINGLE(0,262,263)break;
  case 2:SINGLE(0,309,314)break;
  case 3:
   if(info.leader[0]==4||info.leader[0]==20){DUAL(0,312,315,316)}
   else{DUAL(0,311,315,316)}
   break;
  }
 }
 s->actors[0]->SetDraw(true);
 if(info.leader[1]==13){
  LEFT(1,313,317)
 }else{
  opp=GetOppositeWeapon__Fi(w[1]);
  switch(GetWeaponType__Fii(info.leader[1],10)){
  case 0:case 1:SINGLE(1,265,266)break;
  case 2:SINGLE(1,310,314)break;
  case 3:
   if(info.leader[1]==4||info.leader[1]==20){DUAL(1,312,315,316)}
   else{DUAL(1,311,315,316)}
   break;
  }
 }
 s->actors[1]->SetDraw(true);
 opp=GetOppositeWeapon__Fi(w[2]);
 switch(info.leader[2]){
 case 5:SINGLE(2,268,286)break;
 case 10:SINGLE(2,269,287)break;
 case 1:SINGLE(2,280,302)break;
 case 8:LEFT(2,281,303)break;
 case 26:SINGLE(2,270,288)break;
 case 13:LEFT(2,271,289)break;
 case 21:SINGLE(2,272,290)break;
 case 15:DUAL(2,273,291,292)break;
 case 25:DUAL(2,274,293,294)break;
 case 4:DUAL(2,275,295,296)break;
 case 12:SINGLE(2,276,297)break;
 case 24:SINGLE(2,277,298)break;
 case 16:SINGLE(2,278,299)break;
 case 20:DUAL(2,279,300,301)break;
 case 7:case 9:case 11:SINGLE(2,282,304)break;
 case 2:case 6:case 18:case 19:case 22:case 23:case 27:SINGLE(2,283,305)break;
 case 0:case 14:SINGLE(2,284,306)break;
 case 3:case 17:SINGLE(2,285,307)break;
 }
 s->actors[2]->SetDraw(true);
 SetParallelLight__13CSceneManager(s);
 SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,_13CSceneManager$m_pCamera,info.time,info.weather,10);
 {
  float rot = 0;
  if (!opening.skip) {
   int seed = rand();
   float pi = g_fPI;
   int row = seed % 9;
   float start = -pi;
   float step = pi / 9.0f;
   rot = start + (float)row * step;
  }
  InitStage__2SRi7OP_TIME10OP_WEATHERfb(info.stage,info.time,info.weather,rot,false);
 }
 if((unsigned)(info.time-2)<2){
  int n=GetPotNum__2SRv();
  if(n){
   Pot*p=GetPotPosition__2SRv();CMatrix m;
   m.RotateX(g_fPI);m.RotateY(GetPotRotate__2SRv());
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
 s->step=0;
 s->frames[0]=MOT(264)->data->frames;
 s->frames[1]=MOT(267)->data->frames;
 s->frames[2]=MOT(308)->data->frames;
 {
  Human10 **slot = actors;
  const int *weaponId;
  int oddLocus;
  for (i = 0, oddLocus = 1, weaponId = w; i < 3; ++i, oddLocus += 2, ++slot, ++weaponId) {
   CreateLocus__6CLocusiiP13CBaseModelObjii(
       _10CBaseScene$m_pLocus, i * 2, *weaponId, Shown(&(*slot)->weapon[0]), 0, 1);
   CreateLocus__6CLocusiiP13CBaseModelObjii(
       _10CBaseScene$m_pLocus, oddLocus, *weaponId, Shown(&(*slot)->weapon[1]), 0, 1);
  }
 }
 _nScaleNum=0;
 Trace__FPCce("(Scene10::Init) ... OK\n");
}
