/* CScene04::Init(const _SOpeningInfo &) (0x2d6368).
 * Native member recovery; attachment and reset helpers follow the original stores. */
#pragma interface
struct ModelHeader251{char pad0[16];int bones;};
struct MotionHeader251{char pad0[28];int frames;};
union ModelData251{ModelHeader251*data;};
struct MotionData251{MotionHeader251*data;};
struct Motion251{MotionData251*data;int first,end,current;void Assign(MotionData251*m){data=m;int last=m->data->frames-1;current=0;first=0;end=last;}};
struct Actor251;
struct Matrix246{float values[16];};
struct Vector246{float x,y,z,w;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct BaseObj251{char dw2_a0[0] __attribute__((aligned(16)));Matrix246 root;Vector246 position;float scale;short texture;unsigned char visible,enabled,draw;char padding[3];virtual~BaseObj251();void Visible(bool b){visible=b;}void SetDraw(bool b){draw=b;}};
#else
struct BaseObj251{Matrix246 root;Vector246 position;float scale;short texture;unsigned char visible,enabled,draw;char padding[3];virtual~BaseObj251();void Visible(bool b){visible=b;}void SetDraw(bool b){draw=b;}};
#endif
struct MatrixSet246{Matrix246 local,related,world;};
struct BaseMatrix246{Matrix246 matrix;Vector246 vector;};
struct BaseModel246:BaseObj251{Matrix246 world[2];BaseModel246*parent;int bone;Motion251 motion,previousMotion;MatrixSet246*matrices[2];BaseMatrix246*base;ModelData251*model;int current;int active;virtual~BaseModel246();void Attach(BaseModel246*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData251*p){model=p;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Actor251:BaseModel246{char lightTail[48];void Show(bool b){visible=b;active=b;}void Enable(bool b){SetActive(true);SetDraw(b);}};
#else
struct Actor251:BaseModel246{char lightTail[32];void Show(bool b){visible=b;active=b;}void Enable(bool b){SetActive(true);SetDraw(b);}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth251{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12];int reset;};
#else
struct Cloth251{char pad[0x80b0];int reset;};
#endif
struct Human251:Actor251{Motion251 secondary;Actor251 weapon[2];int pad6;Cloth251*cloth[4];int count;void ResetCloth(){int n=count;for(int i=0;i<n;i++)cloth[i]->reset=1;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene573{void*unknown;int mode,frames[4],leader;Human251*actors[2];};
#else
struct Scene573{int unknown,mode,frames[4],leader;Human251*actors[2];};
#endif
extern MotionData251 *_13CSceneManager$m_motionArray[515];
extern ModelData251 *_13CSceneManager$m_modelArray[515];
extern char _10CBaseScene$m_clothArray[16396];
extern "C" void SetMotion__13CBaseModelObjP11CMotionData(Actor251*,MotionData251*);
extern "C" void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int,void*);
static __inline__ void Attach251(Human251*owner,ModelData251*model,MotionData251*motion,int bone){
 if(model){Actor251*w=&owner->weapon[0];w->model=model;SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else{Actor251*w=&owner->weapon[0];w->SetActive(false);w->Visible(false);w->Detach();}
}
static __inline__ void Attach389(Human251*owner,ModelData251*model,MotionData251*motion,int bone){
 if(model){Actor251*w=&owner->weapon[1];w->model=model;SetMotion__13CBaseModelObjP11CMotionData(w,motion);w->SetActive(true);w->Visible(true);w->Attach(owner,bone);}
 else{Actor251*w=&owner->weapon[1];w->SetActive(false);w->Visible(false);}
}

struct CVector{typedef float Row[4];Row v;CVector(float x,float y,float z,float w=1){v[0]=x;v[1]=y;v[2]=z;v[3]=w;}operator Row&(){return v;}};
struct Cast573{int leader,leader2,stage,time,weather;};struct _SOpeningInfo{char pad[52];Cast573 cast;};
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

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
enum OP_LEADER{};class CScene04 { public: void *unknown;Human251*a,*b;OP_LEADER leader;void Init(const _SOpeningInfo&); };
#else
enum OP_LEADER{};class CScene04 { public: int unknown;Human251*a,*b;OP_LEADER leader;void Init(const _SOpeningInfo&); };
#endif
extern Human251 *_10CBaseScene$m_horseArray[4099];
extern int S04_SOLDIER_NUM,_nHitCnt;
extern float g_fPI;
class CLocus;extern CLocus*_10CBaseScene$m_pLocus;
extern "C" void Unit__7CMatrix(void*),AttachHorse__9CHumanObjP9CHorseObj(Human251*,Human251*),SetSmokeObj__9CEffect3DP13CBaseModelObjUc(CEffect3D*,Actor251*,unsigned char);
extern "C" int CreateLocus__6CLocusiiP13CBaseModelObjii(CLocus*,int,int,Actor251*,int,int);
extern "C" void SetLocusColor__6CLocusiPUcT2(CLocus*,int,unsigned char*,unsigned char*);
extern "C" int GetWeaponID__Fii(int,int);
extern "C" void SetParallelLight__13CSceneManager(void*),SetSparkType__9CEffect3DUc(CEffect3D*,unsigned char);
static __inline__ bool SoldierShown(CScene04*s,int i){return i<S04_SOLDIER_NUM/2-1||(s->leader==13?i==S04_SOLDIER_NUM/2+1:i==S04_SOLDIER_NUM/2);}
static __inline__ void DrawSoldier(CScene04*s,BaseModel246*model,int i){model->SetActive(true);BaseObj251*obj=model;obj->SetDraw(SoldierShown(s,i));}
void CScene04::Init(const _SOpeningInfo&info){
 CScene04*s=this;
 const Cast573&cast=info.cast;int leader=cast.leader,leader2=cast.leader2;
 _13CSceneManager$m_nCurrentTick=0;s->leader=(OP_LEADER)leader;
 s->a=_10CBaseScene$m_leaderArray[leader];s->b=_10CBaseScene$m_leaderArray[leader2];
 s->a->Visible(true);s->a->SetActive(true);s->a->ResetCloth();s->a->SetDraw(true);
 s->b->Visible(false);s->b->SetActive(true);s->b->ResetCloth();s->b->SetDraw(false);
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(7,_10CBaseScene$m_clothArray);
if(cast.leader==13){
for(int i=0;i<S04_SOLDIER_NUM;++i){
 Human251*p=_10CBaseScene$m_soldierArray[i];p->Visible(SoldierShown(s,i));
 Human251*a=_10CBaseScene$m_soldierArray[i];DrawSoldier(s,a,i);
}
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[0],_13CSceneManager$m_motionArray[61]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[1],_13CSceneManager$m_motionArray[62]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[2],_13CSceneManager$m_motionArray[63]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[3],_13CSceneManager$m_motionArray[64]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[4],_13CSceneManager$m_motionArray[79]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[5],_13CSceneManager$m_motionArray[65]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[6],_13CSceneManager$m_motionArray[66]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[7],_13CSceneManager$m_motionArray[67]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[8],_13CSceneManager$m_motionArray[68]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[9],_13CSceneManager$m_motionArray[69]);
{Human251*a=_10CBaseScene$m_soldierArray[0];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[71];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[1];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[72];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[2];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[73];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[3];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[74];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[4];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[72];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[5];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[75];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[6];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[72];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[7];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[72];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[8];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[76];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[9];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[72];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].SetActive(false);a->weapon[1].Visible(false);}
}
else{
for(int i=0;i<S04_SOLDIER_NUM;++i){
 Human251*p=_10CBaseScene$m_soldierArray[i];p->Visible(SoldierShown(s,i));
 Human251*a=_10CBaseScene$m_soldierArray[i];DrawSoldier(s,a,i);
}
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[0],_13CSceneManager$m_motionArray[83]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[1],_13CSceneManager$m_motionArray[84]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[2],_13CSceneManager$m_motionArray[85]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[3],_13CSceneManager$m_motionArray[86]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[4],_13CSceneManager$m_motionArray[79]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[5],_13CSceneManager$m_motionArray[87]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[6],_13CSceneManager$m_motionArray[88]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[7],_13CSceneManager$m_motionArray[89]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[8],_13CSceneManager$m_motionArray[90]);
SetMotion__13CBaseModelObjP11CMotionData(_10CBaseScene$m_soldierArray[9],_13CSceneManager$m_motionArray[91]);
{Human251*a=_10CBaseScene$m_soldierArray[0];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[94];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[1];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[93];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[2];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[95];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[3];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[96];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[4];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[93];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[5];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[93];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[6];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[97];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[7];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[93];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[8];ModelData251*model=_13CSceneManager$m_modelArray[43];MotionData251*motion=_13CSceneManager$m_motionArray[98];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].Show(false);}
{Human251*a=_10CBaseScene$m_soldierArray[9];ModelData251*model=_13CSceneManager$m_modelArray[45];MotionData251*motion=_13CSceneManager$m_motionArray[93];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;Attach251(a,model,motion,bone);a->weapon[1].SetActive(false);a->weapon[1].Visible(false);}
}
if(cast.leader==13){
 SetMotion__13CBaseModelObjP11CMotionData(s->a,_13CSceneManager$m_motionArray[60]);
 Human251*a=s->a;ModelData251*model=_13CSceneManager$m_modelArray[42];MotionData251*motion=_13CSceneManager$m_motionArray[70];int bone=23;bool small=a->model->data->bones<33;if(small)bone=16;
 Actor251*w=&a->weapon[0];w->SetActive(false);w->Visible(false);w->Detach();
 Attach389(a,model,motion,bone);SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D,s->a,0);
 }else{
 Unit__7CMatrix(s->a);Human251*horse=_10CBaseScene$m_horseArray[0];horse->Visible(true);horse->SetActive(true);
 SetMotion__13CBaseModelObjP11CMotionData(horse,_13CSceneManager$m_motionArray[82]);horse->secondary.Assign(_13CSceneManager$m_motionArray[82]);horse->SetDraw(true);
 AttachHorse__9CHumanObjP9CHorseObj(s->a,horse);
 SetMotion__13CBaseModelObjP11CMotionData(s->a,_13CSceneManager$m_motionArray[81]);
 Human251*a=s->a;ModelData251*model=_13CSceneManager$m_modelArray[44];MotionData251*motion=_13CSceneManager$m_motionArray[92];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;
 Attach251(a,model,motion,bone);a->weapon[1].Show(false);
 SetSmokeObj__9CEffect3DP13CBaseModelObjUc(_10CBaseScene$m_pEffect3D,horse,1);
 Actor251*w=&s->a->weapon[0];CreateLocus__6CLocusiiP13CBaseModelObjii(_10CBaseScene$m_pLocus,0,44,w->visible?w:0,1,1);
 unsigned char c1[4]={128,128,128,64},c2[4]={128,128,128,0};SetLocusColor__6CLocusiPUcT2(_10CBaseScene$m_pLocus,0,c1,c2);
 }
 SetMotion__13CBaseModelObjP11CMotionData(s->b,_13CSceneManager$m_motionArray[80]);
 int weapon=GetWeaponID__Fii(cast.leader2,4);Human251*a=s->b;ModelData251*model=_13CSceneManager$m_modelArray[weapon];MotionData251*motion=_13CSceneManager$m_motionArray[78];int bone=25;bool small=a->model->data->bones<33;if(small)bone=18;
 Attach251(a,model,motion,bone);a->weapon[1].Show(false);
 SetAutomaticLightInfo__FP13CLightManagerP7CCamera7OP_TIME10OP_WEATHERi(_13CSceneManager$m_pLightManager,_13CSceneManager$m_pCamera,cast.time,cast.weather,4);
 SetParallelLight__13CSceneManager(s);SetSparkType__9CEffect3DUc(_10CBaseScene$m_pEffect3D,1);_nHitCnt=0;
 if(cast.time==0&&cast.weather==0){CVector sun(-2200,-3400,-2400);CreateSun__9CEffect3DPf(_10CBaseScene$m_pEffect3D,sun);}
 SetFrameBuffEffectInfo__9CEffect2DUcUci(_10CBaseScene$m_pEffect2D,3,5,1);
 InitStage__2SRi7OP_TIME10OP_WEATHERfb(cast.stage,cast.time,cast.weather,g_fPI*0.5f,true);
 Trace__FPCce("(Scene04::Init) ... OK\n");
}
