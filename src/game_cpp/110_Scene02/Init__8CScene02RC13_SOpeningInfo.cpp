/* Native CScene02::Init; attachments retain both weapon models across calls. */
#pragma interface
struct ModelHeader251{char pad0[16];int bones;};
struct MotionHeader251{char pad0[28];int frames;};
struct ModelData251{ModelHeader251*data;};
struct MotionData251{MotionHeader251*data;};
struct Motion251{MotionData251*data;int first,end,current;void Assign(MotionData251*m){data=m;if(m){int last=m->data->frames-1;current=0;first=0;end=last;}}};
struct Actor251;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj251{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[3];virtual~BaseObj251();void Visible(bool b){visible=b;}};
#else
struct BaseObj251{char pad0[86];unsigned char visible,pad1,draw;char pad2[3];virtual~BaseObj251();void Visible(bool b){visible=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Actor251:BaseObj251{char pad2[128];Actor251*parent;int bone;Motion251 motion;char pad3[48];ModelData251*model;int pad4;bool active;char pad5[56];void Attach(Actor251*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData251*p){model=p;}void Show(bool b){SetActive(b);Visible(b);}void Enable(bool b){SetActive(b);draw=b;}};
#else
struct Actor251:BaseObj251{char pad2[128];Actor251*parent;int bone;Motion251 motion;char pad3[28];ModelData251*model;int pad4;bool active;char pad5[32];void Attach(Actor251*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData251*p){model=p;}void Show(bool b){SetActive(b);Visible(b);}void Enable(bool b){SetActive(b);draw=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth251{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12];bool reset;};
#else
struct Cloth251{char pad[0x80b0];bool reset;};
#endif
struct Human251:Actor251{Motion251 secondary;Actor251 weapon[2];int pad6;Cloth251*cloth[4];int count;void ResetCloth(){int n=count;for(int i=0;i<n;i++)cloth[i]->reset=1;}};
extern MotionData251 *_13CSceneManager$m_motionArray[515];
extern ModelData251 *_13CSceneManager$m_modelArray[515];
extern char _10CBaseScene$m_clothArray[16396];
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor251*,MotionData251*);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int,void*);
static __inline__ void Attach251(Human251*owner,ModelData251*model,MotionData251*motion,int bone){
 if(model){Actor251*w=&owner->weapon[0];w->SetModel(model);SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else{Actor251*w=&owner->weapon[0];w->SetActive(false);w->Visible(false);w->Detach();}
}
static __inline__ void Attach389(Human251*owner,ModelData251*model,MotionData251*motion,int bone){
 if(model){Actor251*w=&owner->weapon[1];w->SetModel(model);SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else{Actor251*w=&owner->weapon[1];w->SetActive(false);w->Visible(false);}
}
struct CVector{typedef float Row[4];Row v;CVector(float x,float y,float z,float w=1){v[0]=x;v[1]=y;v[2]=z;v[3]=w;}operator Row&(){return v;}};
struct CMatrix{float m[4][4];void Unit();void RotateX(float);void RotateY(float);CMatrix(){Unit();}};
struct PotPosition { float x,y,z; };
struct Pot {
 PotPosition rotation, pos;
};
struct Scene02Info{int leader[2],stage,time,weather;};
struct _SOpeningInfo{char pad[16];Scene02Info scene02;char pad2[0xd0-16-sizeof(Scene02Info)];int skip;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CScene02 { public: void *unknown;Human251*actors[2];void Init(const _SOpeningInfo&); };
#else
class CScene02 { public: int unknown;Human251*actors[2];void Init(const _SOpeningInfo&); };
#endif
extern Human251 *_10CBaseScene$m_leaderArray[4099];
extern int _13CSceneManager$m_nCurrentTick,_nHitCnt,_nPairPatern;
extern float g_fPI;
class CEffect3D;class CEffect2D;class CLightManager;class CCamera;class CLocus;
extern CEffect3D*_10CBaseScene$m_pEffect3D;
extern CEffect2D*_10CBaseScene$m_pEffect2D;
extern CLocus*_10CBaseScene$m_pLocus;
extern MotionData251*_10CBaseScene$m_pCameraMotion;
extern CLightManager*_13CSceneManager$m_pLightManager;
extern CCamera*_13CSceneManager$m_pCamera;
extern "C" int GetWeaponID__Fii(int,int),GetOppositeWeapon__Fi(int),GetWeaponType__Fii(int,int),rand(void);
extern "C" int CreateLocus__6CLocusiiP13CBaseModelObjii(CLocus*,int,int,Actor251*,int,int);
extern "C" void SetSparkType__9CEffect3DUc(CEffect3D*,unsigned char),CreateSun__9CEffect3DPf(CEffect3D*,float*),SetIndelible__9CEffect3DPfi(CEffect3D*,float*,int);
extern "C" void SetFrameBuffEffectInfo__9CEffect2DUcUci(CEffect2D*,unsigned char,unsigned char,int),InitStage__2SRi7OP_TIME10OP_WEATHERfb(int,int,int,float,bool);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(CLightManager*,CCamera*,int,int,int),Trace__FPCce(const char*,...);
extern "C" int GetPotNum__2SRv(void);extern "C" Pot*GetPotPosition__2SRv(void);extern "C" float GetPotRotate__2SRv(void);
extern "C" void sceVu0ApplyMatrix(float*,CMatrix*,float*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" void *memset(void*,int,__SIZE_TYPE__);
#else
extern "C" void *memset(void*,int,unsigned int);
#endif
static __inline__ int Bone(Human251*a){int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;return bone;}
static __inline__ int Locus(int n,int w,Actor251*a){if(CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus,n,w,a->visible?a:0,0,1))n++;return n;}
void CScene02::Init(const _SOpeningInfo&opening){
 CScene02*s=this;
 const Scene02Info&info=opening.scene02;
 int locus,w,opp,type,pat;Human251*a;
 _13CSceneManager$m_nCurrentTick=0;
 _nHitCnt=0;
 s->actors[0]=_10CBaseScene$m_leaderArray[info.leader[0]];
 s->actors[1]=_10CBaseScene$m_leaderArray[info.leader[1]];
 s->actors[0]->Visible(true);s->actors[0]->SetActive(true);s->actors[0]->ResetCloth();
 s->actors[1]->Visible(true);s->actors[1]->SetActive(true);s->actors[1]->ResetCloth();
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(1,_10CBaseScene$m_clothArray);
 locus=0;
 w=GetWeaponID__Fii(info.leader[0],2);opp=GetOppositeWeapon__Fi(w);type=GetWeaponType__Fii(w,0);
 switch(type){
 case 0:case 1:
  SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],_13CSceneManager$m_motionArray[24]);
  a=s->actors[0];Attach251(a,_13CSceneManager$m_modelArray[w],_13CSceneManager$m_motionArray[25],Bone(a));
  a->weapon[1].Show(false);pat=0;break;
 case 2:
  SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],_13CSceneManager$m_motionArray[20]);
  a=s->actors[0];Attach251(a,_13CSceneManager$m_modelArray[w],_13CSceneManager$m_motionArray[21],Bone(a));
  a->weapon[1].Show(false);pat=2;break;
 case 3:{
  SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],_13CSceneManager$m_motionArray[28]);
  Human251 *owner = s->actors[0];
  ModelData251 *right = _13CSceneManager$m_modelArray[w];
  ModelData251 *left = _13CSceneManager$m_modelArray[opp];
  MotionData251 *rightMotion = _13CSceneManager$m_motionArray[30];
  MotionData251 *leftMotion = _13CSceneManager$m_motionArray[29];
  int rightBone = 25, leftBone = 16;
  bool small = owner->model->data->bones < 33;
  if (small) rightBone = 18;
  if (!small) leftBone = 23;
  Attach251(owner, right, rightMotion, rightBone);
  Attach389(owner, left, leftMotion, leftBone);
  pat=3;break;}
 default:pat=0;break;
 }
 locus=Locus(locus,w,&s->actors[0]->weapon[0]);
 locus=Locus(locus,w,&s->actors[0]->weapon[1]);
 w=GetWeaponID__Fii(info.leader[1],2);opp=GetOppositeWeapon__Fi(w);type=GetWeaponType__Fii(w,0);
 switch(type){
 case 0:case 1:
  SetMotion__13CBaseModelObjP11CMotionData(s->actors[1],_13CSceneManager$m_motionArray[26]);
  a=s->actors[1];Attach251(a,_13CSceneManager$m_modelArray[w],_13CSceneManager$m_motionArray[27],Bone(a));
  a->weapon[1].Show(false);
  switch(pat){case 0:_nPairPatern=4;break;case 2:_nPairPatern=1;break;case 3:_nPairPatern=7;break;}
  break;
 case 2:
  SetMotion__13CBaseModelObjP11CMotionData(s->actors[1],_13CSceneManager$m_motionArray[22]);
  a=s->actors[1];Attach251(a,_13CSceneManager$m_modelArray[w],_13CSceneManager$m_motionArray[23],Bone(a));
  a->weapon[1].Show(false);
  switch(pat){case 0:_nPairPatern=3;break;case 3:_nPairPatern=6;break;case 2:_nPairPatern=0;break;}
  break;
 case 3:{
  SetMotion__13CBaseModelObjP11CMotionData(s->actors[1],_13CSceneManager$m_motionArray[31]);
  Human251 *owner = s->actors[1];
  ModelData251 *right = _13CSceneManager$m_modelArray[w];
  ModelData251 *left = _13CSceneManager$m_modelArray[opp];
  MotionData251 *rightMotion = _13CSceneManager$m_motionArray[33];
  MotionData251 *leftMotion = _13CSceneManager$m_motionArray[32];
  int rightBone = 25, leftBone = 16;
  bool small = owner->model->data->bones < 33;
  if (small) rightBone = 18;
  if (!small) leftBone = 23;
  Attach251(owner, right, rightMotion, rightBone);
  Attach389(owner, left, leftMotion, leftBone);
  switch(pat){case 0:_nPairPatern=5;break;case 2:_nPairPatern=2;break;case 3:_nPairPatern=8;break;}
  break;}
 default:_nPairPatern=0;break;
 }
 locus=Locus(locus,w,&s->actors[1]->weapon[0]);
 Locus(locus,w,&s->actors[1]->weapon[1]);
 _10CBaseScene$m_pCameraMotion=_13CSceneManager$m_motionArray[34];
 SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,_13CSceneManager$m_pCamera,info.time,info.weather,2);
 s->actors[0]->draw=1;s->actors[1]->draw=1;
 SetSparkType__9CEffect3DUc(_10CBaseScene$m_pEffect3D,0);
 SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D,2,6,1);
 {float rot=0;if(!opening.skip)rot=-g_fPI+(float)(rand()%9)*(g_fPI/9.0f);
 InitStage__2SRi7OP_TIME10OP_WEATHERfb(info.stage,info.time,info.weather,rot,true);}
 if(info.time==0&&info.weather==0){CVector sun(2000,-1850,1000,1);CreateSun__9CEffect3DPf(_10CBaseScene$m_pEffect3D,sun);}
 if((unsigned)(info.time-2)<2){
  int n=GetPotNum__2SRv();
  if(n){
   Pot*p=GetPotPosition__2SRv();CMatrix m;
   m.RotateX(g_fPI);m.RotateY(GetPotRotate__2SRv());
   if (n > 0) {
    int remaining = n;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    __UINTPTR_TYPE__ positionAddress = reinterpret_cast<__UINTPTR_TYPE__>(p) + sizeof(p->rotation);
#else
    unsigned int positionAddress = reinterpret_cast<unsigned int>(p) + sizeof(p->rotation);
#endif
    do {
     const PotPosition *pos = reinterpret_cast<const PotPosition *>(positionAddress);
     float v[4] __attribute__((aligned(16)));
     memset(v, 0, sizeof(v));
     v[3] = 1.0f;
     v[0] = pos->x;
     v[1] = pos->y;
     v[2] = pos->z;
     sceVu0ApplyMatrix(v, &m, v);
     v[1] = -180.0f;
     SetIndelible__9CEffect3DPfi(_10CBaseScene$m_pEffect3D, v, 0);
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
 Trace__FPCce("(CScene02::Init) ... OK\n");
}
