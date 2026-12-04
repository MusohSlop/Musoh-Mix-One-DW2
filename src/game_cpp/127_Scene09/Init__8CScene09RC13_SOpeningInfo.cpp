/* CScene09::Init(const _SOpeningInfo &), recovered native member.
 * Weapon helpers share the Scene10 layout. */
struct ModelHeader09{char pad0[16];int bones;};
struct MotionHeader09{char pad0[28];int frames;};
struct ModelData09{ModelHeader09*data;};
struct MotionData09{MotionHeader09*data;};
struct Motion09{MotionData09*data;int first,end,current;void Range(MotionData09*m){data=m;int last=m->data->frames-1;current=0;first=0;end=last;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj09{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[3];void*vtbl;void Visible(bool b){visible=b;}};
#else
struct BaseObj09{char pad0[86];unsigned char visible,pad1,draw;char pad2[3];void*vtbl;void Visible(bool b){visible=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Actor09:BaseObj09{char pad2[128];Actor09*parent;int bone;Motion09 motion;char pad3[48];ModelData09*model;int pad4;int active;char pad5[56];
#else
struct Actor09:BaseObj09{char pad2[128];Actor09*parent;int bone;Motion09 motion;char pad3[28];ModelData09*model;int pad4;int active;char pad5[32];
#endif
 void Attach(Actor09*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData09*p){model=p;}void Show(bool b){Visible(b);SetActive(b);}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth09{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad0[86];unsigned char visible;char pad[5]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12];int reset;void Visible(bool b){visible=b;}};
#else
struct Cloth09{char pad0[86];unsigned char visible;char pad[0x80b0-87];int reset;void Visible(bool b){visible=b;}};
#endif
struct Human09:Actor09{Motion09 secondary;Actor09 weapon[2];int pad6;Cloth09*cloth[4];int count;
 void SetSecondary(MotionData09*m){secondary.data=m;if(m)secondary.Range(m);}void ResetCloth(){int n=count;for(int i=0;i<n;i++)cloth[i]->reset=1;}};
extern MotionData09 *_13CSceneManager$m_motionArray[515];
extern ModelData09 *_13CSceneManager$m_modelArray[515];
extern Cloth09 *_10CBaseScene$m_clothArray[4099];
extern "C" void Activate__9CClothObjb(Cloth09*,bool);
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor09*,MotionData09*);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int,void*);
#define MOT(n) _13CSceneManager$m_motionArray[n]
#define MDL(n) _13CSceneManager$m_modelArray[n]
static __inline__ Actor09*Shown(Actor09*r){if(!r->visible)r=0;return r;}
static __inline__ bool IsSmall(Human09*a){return a->model->data->bones<33;}
static __inline__ void HideL(Human09*owner){Actor09*w=&owner->weapon[1];w->SetActive(false);w->Visible(false);}
static __inline__ void AttachR(Human09*owner,ModelData09*model,MotionData09*motion,int bone){
 if(model){Actor09*w=&owner->weapon[0];w->SetModel(model);SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else{Actor09*w=&owner->weapon[0];w->SetActive(false);w->Visible(false);w->Detach();}
}
static __inline__ void AttachL(Human09*owner,ModelData09*model,MotionData09*motion,int bone){
 if(model){Actor09*w=&owner->weapon[1];w->SetModel(model);SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else HideL(owner);
}
static __inline__ void Single(Human09*a,ModelData09*model,MotionData09*motion){
 AttachR(a,model,motion,IsSmall(a)?18:25);HideL(a);
}
static __inline__ void Left(Human09*a,ModelData09*model,MotionData09*motion){
 int bone=IsSmall(a)?16:23;
 Actor09*r=&a->weapon[0];r->Detach();r->Visible(false);r->SetActive(false);
 AttachL(a,model,motion,bone);
}
static __inline__ void Dual(Human09*a,ModelData09*mr,ModelData09*ml,MotionData09*wr,MotionData09*wl){
 bool small=IsSmall(a);int br=small?18:25,bl=!small?23:16;
 AttachR(a,mr,wr,br);AttachL(a,ml,wl,bl);
}
struct Scene09Info{int leader[3],stage,time,weather;};
struct _SOpeningInfo{char pad[160];Scene09Info scene09;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CScene09 { public: void *unknown;Human09*actors[3];void Init(const _SOpeningInfo&); };
#else
class CScene09 { public: int unknown;Human09*actors[3];void Init(const _SOpeningInfo&); };
#endif
extern Human09 *_10CBaseScene$m_leaderArray[4099];
extern int _13CSceneManager$m_nCurrentTick;
extern unsigned char _vFadeColor[4];
class CLightManager;class CCamera;
extern CLightManager*_13CSceneManager$m_pLightManager;
extern CCamera*_13CSceneManager$m_pCamera;
extern "C" int GetWeaponID__Fii(int,int),GetOppositeWeapon__Fi(int);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(CLightManager*,CCamera*,int,int,int),Trace__FPCce(const char*,...);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void SetParallelLight__13CSceneManager(CScene09*),SetStageVisible__2SRb(int);   /* as defined */
#define SetStageVisible__2SRb(b) (SetStageVisible__2SRb)((bool)(b))   /* the caller passes a bool */
#else
extern "C" void SetParallelLight__13CSceneManager(CScene09*),SetStageVisible__2SRb(bool);
#endif

#define SINGLE(i,am,wm) \
 SetMotion__13CBaseModelObjP11CMotionData(actors[i],MOT(am)); \
 Single(actors[i],MDL(w[i]),MOT(wm));
#define LEFT(i,am,wm) \
 SetMotion__13CBaseModelObjP11CMotionData(actors[i],MOT(am)); \
 Left(actors[i],MDL(w[i]),MOT(wm));
#define DUAL(i,am,wl,wr) \
 SetMotion__13CBaseModelObjP11CMotionData(actors[i],MOT(am)); \
 Dual(actors[i],MDL(w[i]),MDL(GetOppositeWeapon__Fi(w[i])),MOT(wr),MOT(wl));

void CScene09::Init(const _SOpeningInfo&opening){
 const Scene09Info&info=opening.scene09;
 int w[3];int i;
 _13CSceneManager$m_nCurrentTick=0;
 Activate__9CClothObjb(_10CBaseScene$m_clothArray[0],true);
 _10CBaseScene$m_clothArray[0]->Visible(true);
 for(i=0;i<3;i++){
  w[i]=GetWeaponID__Fii(info.leader[i],9);
  actors[i]=_10CBaseScene$m_leaderArray[info.leader[i]];
  actors[i]->Visible(true);actors[i]->SetActive(true);
  actors[i]->ResetCloth();
 }
 switch(info.leader[0]){
 case 24:SetMotion__13CBaseModelObjP11CMotionData(actors[0],MOT(224));break;
 case 6:SetMotion__13CBaseModelObjP11CMotionData(actors[0],MOT(225));break;
 case 27:SetMotion__13CBaseModelObjP11CMotionData(actors[0],MOT(226));break;
 case 18:SetMotion__13CBaseModelObjP11CMotionData(actors[0],MOT(227));break;
 case 22:SetMotion__13CBaseModelObjP11CMotionData(actors[0],MOT(228));break;
 case 23:SetMotion__13CBaseModelObjP11CMotionData(actors[0],MOT(229));break;
 case 2:SetMotion__13CBaseModelObjP11CMotionData(actors[0],MOT(230));break;
 }
 if(info.leader[0]==2){
  Human09*a=actors[0];Actor09*r=&a->weapon[0];r->SetActive(false);r->Visible(false);r->Detach();
  HideL(a);
 }else{
  Single(actors[0],MDL(w[0]),MOT(231));
 }
 for(i=1;i<3;i++){
  switch(info.leader[i]){
  case 1:SINGLE(i,235,236)break;
  case 4:DUAL(i,237,260,261)break;
  case 5:SINGLE(i,238,239)break;
  case 8:SINGLE(i,240,241)break;
  case 10:SINGLE(i,242,243)break;
  case 12:SINGLE(i,244,231)break;
  case 13:LEFT(i,245,246)break;
  case 15:DUAL(i,247,260,261)break;
  case 16:SINGLE(i,248,249)break;
  case 20:DUAL(i,250,260,261)break;
  case 21:SINGLE(i,251,231)break;
  case 25:DUAL(i,252,260,261)break;
  case 26:SINGLE(i,253,231)break;
  default:
   switch(GetWeaponID__Fii(info.leader[i],9)){
   case 52:SINGLE(i,254,259)break;
   case 44:SINGLE(i,255,258)break;
   case 46:SINGLE(i,256,231)break;
   default:SINGLE(i,257,231)break;
   }
   break;
  }
 }
 actors[1]->SetSecondary(MOT(232));
 actors[2]->SetSecondary(MOT(233));
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(22,_10CBaseScene$m_clothArray);
 {Human09*a=actors[1];for(int j=0;j<a->count;j++)Activate__9CClothObjb(a->cloth[j],false);}
 {Human09*a=actors[2];for(int j=0;j<a->count;j++)Activate__9CClothObjb(a->cloth[j],false);}
 SetParallelLight__13CSceneManager(this);
 SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,_13CSceneManager$m_pCamera,info.time,info.weather,9);
 _vFadeColor[3]=128;
 SetStageVisible__2SRb(false);
 Trace__FPCce("(Scene09::Init) ... OK\n");
}
