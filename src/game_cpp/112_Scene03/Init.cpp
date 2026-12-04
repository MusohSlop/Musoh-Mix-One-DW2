struct ModelHeader251{char pad0[16];int bones;};
struct MotionHeader251{char pad0[28];int frames;};
struct ModelData251{ModelHeader251*data;};
struct MotionData251 {
 union { unsigned int data; MotionHeader251 *header; };
 MotionHeader251 *Header() const { return header; }
};
struct Motion251{MotionData251*data;int first,end,current;void Assign(MotionData251*m){data=m;if(m){int last=m->Header()->frames-1;current=0;first=0;end=last;}}};
struct Actor251;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj251{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[3];void*vtbl;void Visible(bool b){visible=b;}};
#else
struct BaseObj251{char pad0[86];unsigned char visible,pad1,draw;char pad2[3];void*vtbl;void Visible(bool b){visible=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Actor251:BaseObj251{char pad2[128];Actor251*parent;int bone;Motion251 motion;char pad3[48];ModelData251*model;int pad4;bool active;char pad5[56];void Attach(Actor251*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData251*p){model=p;}void Show(bool b){active=b;visible=b;}void Enable(bool b){SetActive(b);draw=b;}};
#else
struct Actor251:BaseObj251{char pad2[128];Actor251*parent;int bone;Motion251 motion;char pad3[28];ModelData251*model;int pad4;bool active;char pad5[32];void Attach(Actor251*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData251*p){model=p;}void Show(bool b){active=b;visible=b;}void Enable(bool b){SetActive(b);draw=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth251{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12];bool reset;};
#else
struct Cloth251{char pad[0x80b0];bool reset;};
#endif
struct Human251:Actor251{Motion251 secondary;Actor251 weapon[2];int pad6;Cloth251*cloth[4];int count;void ResetCloth(){for(int i=0;i<count;i++)cloth[i]->reset=true;}};
struct _SOpeningInfo;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CScene03 { public: void *unknown; int mode,frames[4],leader;Human251*actors[2];void Init(const _SOpeningInfo&); };
#else
class CScene03 { public: int unknown,mode,frames[4],leader;Human251*actors[2];void Init(const _SOpeningInfo&); };
#endif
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
struct CVector{typedef float Row[4];Row v;CVector(float x,float y,float z,float w=1){v[0]=x;v[1]=y;v[2]=z;v[3]=w;}operator Row&(){return v;}} __attribute__((aligned(16)));
struct Scene03Info{int leader,stage,time,weather;};struct _SOpeningInfo{char pad[36];Scene03Info scene03;};
extern Human251 *_10CBaseScene$m_leaderArray[4099],*_10CBaseScene$m_soldierArray[4099];
extern int _13CSceneManager$m_nCurrentTick;
class CEffect3D;class CEffect2D;class CLightManager;class CCamera;
extern CEffect3D*_10CBaseScene$m_pEffect3D;
extern CEffect2D*_10CBaseScene$m_pEffect2D;
extern CLightManager*_13CSceneManager$m_pLightManager;
extern CCamera*_13CSceneManager$m_pCamera;
extern "C" void CreateSun__9CEffect3DPf(CEffect3D*,float*),SetObjectForLenzflare__9CEffect3DP13CBaseModelObjUc(CEffect3D*,Actor251*,unsigned char);
extern "C" void SetFrameBuffEffectInfo__9CEffect2DUcUci(CEffect2D*,unsigned char,unsigned char,int),InitStage__2SRi7OP_TIME10OP_WEATHERfb(int,int,int,float,bool);
extern "C" void SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(CLightManager*,CCamera*,int,int,int),Trace__FPCce(const char*,...);
void CScene03::Init(const _SOpeningInfo&opening){
 CScene03*s=this;
 const Scene03Info&info=opening.scene03;int leader=info.leader;
 _13CSceneManager$m_nCurrentTick=0;s->leader=leader;
 s->actors[0]=_10CBaseScene$m_leaderArray[leader];s->actors[1]=_10CBaseScene$m_soldierArray[0];
 s->actors[0]->Visible(true);s->actors[0]->Enable(true);s->actors[0]->ResetCloth();
 s->actors[1]->Visible(false);s->actors[1]->Enable(false);s->actors[1]->ResetCloth();
 SetMotion__13CBaseModelObjP11CMotionData(s->actors[0],_13CSceneManager$m_motionArray[35]);
 {
  Human251 *a = s->actors[0];
  ModelData251 *model = _13CSceneManager$m_modelArray[43];
  MotionData251 *motion = _13CSceneManager$m_motionArray[36];
  int bone = 25;
  bool small = a->model->data->bones < 33;
  if (small) bone = 18;
  Attach251(a, model, motion, bone);
  a->weapon[1].Show(false);
 }
 SetMotion__13CBaseModelObjP11CMotionData(s->actors[1], _13CSceneManager$m_motionArray[38]);
 {
  Human251 *a = s->actors[1];
  ModelData251 *model = _13CSceneManager$m_modelArray[45];
  MotionData251 *motion = _13CSceneManager$m_motionArray[39];
  int bone = 25;
  bool small = a->model->data->bones < 33;
  if (small) bone = 18;
  Attach251(a, model, motion, bone);
  a->weapon[1].Show(false);
 }
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(2,_10CBaseScene$m_clothArray);
 s->frames[0]=_13CSceneManager$m_motionArray[37]->Header()->frames;
 s->frames[1]=_13CSceneManager$m_motionArray[40]->Header()->frames;
 s->frames[2]=_13CSceneManager$m_motionArray[41]->Header()->frames;
 s->frames[3]=_13CSceneManager$m_motionArray[45]->Header()->frames;
 CVector sun(0,-1900,2800,1);CreateSun__9CEffect3DPf(_10CBaseScene$m_pEffect3D,sun);
 SetObjectForLenzflare__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D,s->actors[0],0);
 SetObjectForLenzflare__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D,s->actors[1],0);
 SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D,3,5,1);
 InitStage__2SRi7OP_TIME10OP_WEATHERfb(info.stage,info.time,info.weather,0,false);
 SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,_13CSceneManager$m_pCamera,info.time,info.weather,3);
 s->mode=0;Trace__FPCce("(Scene03::Init) ... OK\n");
}
