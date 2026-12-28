#include "region.h"
class CModelData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CBaseObj is 16-aligned on x86-64, its derived members from 0x70 (include/141_ClothObj.h) */
struct Obj {char dw2_a0[0] __attribute__((aligned(16)));char pad[92];virtual ~Obj();virtual void Update();};
#else
struct Obj {char pad[92];virtual ~Obj();virtual void Update();};
#endif
struct Header {char pad[28];int frames;};
struct Motion {Header* header;};
struct MotionState {Motion* data;int current,end,other;void Start(Motion*m){data=m;int last=m->header->frames-1;other=0;current=0;end=last;}void Set(Motion*m){data=m;if(m){int last=m->header->frames-1;other=0;current=0;end=last;}}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor's cloth (CClothObj) and its reset flag at the x86-64 offset (m_reset 0x10104,
   include/141_ClothObj.h). At 0x80b0 the 64-bit program set a byte of the cloth's second primitive list and left
   the cloths of scene 3's third cut unreset (the opening's feathers from tick 2002 not where the 32-bit program
   has them) */
struct Model {char pad[0x10104];bool active;};
#else
struct Model {char pad[0x80b0];bool active;};
#endif
struct Matrix247{float values[16];};
struct Vector247{float x,y,z,w;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
struct BaseObj247{char dw2_a0[0] __attribute__((aligned(16)));Matrix247 root;Vector247 position;float scale;short texture;unsigned char visible,active,enabled;char pad[3];virtual~BaseObj247();void Visible(bool b){visible=b;}void Enable(bool b){enabled=b;}};
#else
struct BaseObj247{Matrix247 root;Vector247 position;float scale;short texture;unsigned char visible,active,enabled;char pad[3];virtual~BaseObj247();void Visible(bool b){visible=b;}void Enable(bool b){enabled=b;}};
#endif
struct PrimaryMotion247{Motion*data;int first,last,counter;
#if DW2_REGION >= DW2_REGION_EU
void Set(Motion*m,int f){data=m;int l=m->header->frames;first=f;last=l;counter=f;}
#endif
};
struct MatrixSet247{Matrix247 local,related,world;};
struct BaseMatrix247{Matrix247 matrix;Vector247 vector;};
struct BaseModel247:BaseObj247{Matrix247 world[2];BaseModel247*parent;int bone;PrimaryMotion247 primary,previous;MatrixSet247*matrices[2];BaseMatrix247*base;CModelData*model;int current;bool active;virtual~BaseModel247();void SetActive(bool b){active=b;}BaseModel247&ExchangeModel(CModelData*&previous,CModelData*replacement){previous=model;model=replacement;return*this;}
#if DW2_REGION >= DW2_REGION_EU
void SetMotionAt(Motion*m,int f);
#endif
};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct Part:BaseModel247{char lightTail[48];};
#else
struct Part:BaseModel247{char lightTail[32];};
#endif
struct Actor:Part{MotionState motion;Part sub[2];int pad976;Model*models[4];int count;void SetExtra(Motion*m){motion.data=m;if(m)motion.Start(m);}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CScene03 { public: void *unknown; int phase,deadlines[3],finish,type;Actor*a,*b;int Update(); };
#else
class CScene03 { public: int unknown,phase,deadlines[3],finish,type;Actor*a,*b;int Update(); };
#endif
struct Vector {float x,y,z,w;Vector(){}Vector(float X,float Y,float Z,float W){x=X;y=Y;z=Z;w=W;}} __attribute__((aligned(16)));
struct Color {unsigned char r,g,b,a;};
/* Original local color constants occupy separate initialized data spans. */
static const Color yellow __attribute__((section(".color0")))={255,255,32,128};
static const Color white __attribute__((section(".color1")))={255,255,255,64};
extern Obj *effect2d,*effect3d,*locus;extern void* camera;extern Motion* motions[515];extern CModelData* models[515];extern void* cloth[4099];extern CModelData* savedModel;extern int tick;
extern "C" {
int Update__10CBaseScene(CScene03*);
void SetMotion__13CBaseModelObjP11CMotionData(Actor*,Motion*);
void SetFrameBuffEffectInfo__9CEffect2DUcUci(Obj*,unsigned char,unsigned char,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void SetStageVisible__2SRb(int);   /* as defined */
#define SetStageVisible__2SRb(b) (SetStageVisible__2SRb)((bool)(b))   /* the caller passes a bool */
#else
void SetStageVisible__2SRb(bool);
#endif
void InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(int,void*);
int CreateLocus__6CLocusiiP13CBaseModelObjii(Obj*,int,int,Actor*,int,int);
void SetLocusColor__6CLocusiPUcT2(Obj*,int,Color*,Color*);
void SetFlash__9CEffect2D(Obj*);void DeleteLocus__6CLocusi(Obj*,int);
void SetCameraMotion__13CSceneManagerP11CMotionDatai(CScene03*,Motion*,int);
void SetCamera__7CCameraR7CVectorT1f(void*,Vector&,Vector&,float);
void SetLocusEdgePosition__6CLocusiPfT2(Obj*,int,Vector*,Vector*);
int GetWeaponPosition__6CLocusiPf(Obj*,int,Vector*);
void CreateSun__9CEffect3DPf(Obj*,Vector*);void SetSunColor__9CEffect3DPUc(Obj*,Color*);
void SetPlane__9CEffect3DPfiP13CBaseModelObj(Obj*,Vector*,int,Actor*);
}
#if DW2_REGION >= DW2_REGION_EU
/* SLES_500.57: case 3 starts motion 42 at frame 21 and rebuilds the base matrices from the skeleton nodes. */
struct Node247{char pad[16];float scale[3];float pad1;float rotate[3];float pad2;float translate[3];};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: CModelData::SSkeletonObj (include/177_ModelObj.h) has three pointers after node, and CModelData the prim
   pointer before skeleton: 0xa0-byte records at 0x10 in 64-bit. With the PS2's 0x90 the second node on was read
   from the wrong record, and the attract opening ended at a null node (EU, FR, DE x64) */
struct Skeleton247{char pad[128];Node247*node;void*tail[3];};
struct ModelHeader247{char pad[16];int count;};
struct ModelData247{union{ModelHeader247*header;char*raw;};void*prims;Skeleton247*skeleton;
#else
struct Skeleton247{char pad[128];Node247*node;char pad2[12];};
struct ModelHeader247{char pad[16];int count;};
struct ModelData247{union{ModelHeader247*header;char*raw;};int pad;Skeleton247*skeleton;
#endif
  int GetNodeCount(){return header->count;}Skeleton247*GetSkeleton(int i){return &skeleton[i];}};
extern "C" {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void*memset(void*,int,__SIZE_TYPE__);
#else
void*memset(void*,int,unsigned int);
#endif
void RotateX__7CMatrixf(Matrix247*,float);void RotateY__7CMatrixf(Matrix247*,float);void RotateZ__7CMatrixf(Matrix247*,float);
void Translate__7CMatrixRC7CVector(Matrix247*,const Vector&);
}
inline void BaseModel247::SetMotionAt(Motion*m,int f){
  primary.Set(m,f);
  for(int i=0;i<((ModelData247*)model)->GetNodeCount();i++){
   Matrix247*mat=&base[i].matrix;
   Node247*node=((ModelData247*)model)->GetSkeleton(i)->node;
   float sx=node->scale[0],sy=node->scale[1],sz=node->scale[2];
   memset(mat,0,sizeof(Matrix247));
   mat->values[0]=sx;mat->values[5]=sy;mat->values[10]=sz;mat->values[15]=1.0f;
   RotateX__7CMatrixf(mat,node->rotate[0]);RotateY__7CMatrixf(mat,node->rotate[1]);RotateZ__7CMatrixf(mat,node->rotate[2]);
   Translate__7CMatrixRC7CVector(mat,Vector(node->translate[0],node->translate[1],node->translate[2],0));
   BaseMatrix247*bm=&base[i];bm->vector.x=node->scale[0];bm->vector.y=node->scale[1];bm->vector.z=node->scale[2];
  }
}
#define SCENE03_ACT_TICK 53
#else
#define SCENE03_ACT_TICK 64
#endif
int CScene03::Update(){
 CScene03*s=this;
 if(s->phase==0){if(tick==1)s->a->primary.counter=0;else if(tick==2)s->a->primary.counter=2;}
 Color c=yellow,z={0};Vector p(68.2f,-337.1f,358.5f,1),at(50.3f,-95,141.9f,1);
 if(tick==s->deadlines[s->phase]){
 ++s->phase;switch(s->phase){
 case 1:{s->a->Visible(false);Actor*a=s->a;a->Enable(false);a->SetActive(false);s->b->Visible(true);Actor*b=s->b;b->Enable(true);b->SetActive(true);
 SetMotion__13CBaseModelObjP11CMotionData(s->a,motions[35]);s->a->motion.data=0;SetMotion__13CBaseModelObjP11CMotionData(s->b,motions[38]);SetFrameBuffEffectInfo__9CEffect2DUcUci(effect2d,3,5,0);break;}
 case 2:{
 SetStageVisible__2SRb(false);
 {
  BaseModel247 *model = s->b;
  model->ExchangeModel(savedModel, models[85]);
 }
 s->a->Visible(false);Actor*a=s->a;a->Enable(false);a->SetActive(false);s->b->Visible(true);s->b->Visible(false);Actor*b=s->b;b->Enable(false);b->SetActive(true);
 SetMotion__13CBaseModelObjP11CMotionData(s->a,motions[35]);SetMotion__13CBaseModelObjP11CMotionData(s->b,motions[41]);CreateLocus__6CLocusiiP13CBaseModelObjii(locus,0,0,s->b,0,0);SetLocusColor__6CLocusiPUcT2(locus,0,&c,&z);SetFlash__9CEffect2D(effect2d);SetFrameBuffEffectInfo__9CEffect2DUcUci(effect2d,3,5,1);break;}
 case 3:{
 SetStageVisible__2SRb(true);s->a->Visible(true);
 {
  Actor *a = s->a;
  a->SetActive(true);
  for (int i = 0; i < a->count; i++) a->models[i]->active = true;
 }
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(5,cloth);s->a->Enable(true);
 if(s->type==20||s->type==4)SetMotion__13CBaseModelObjP11CMotionData(s->a,motions[53]);else{
#if DW2_REGION >= DW2_REGION_EU
  s->a->SetMotionAt(motions[42],21);
#else
  SetMotion__13CBaseModelObjP11CMotionData(s->a,motions[42]);
#endif
 }
 Actor*a=s->a;Part*p=&a->sub[0];p->Visible(false);p->active=false;p->parent=0;Part*q=&a->sub[1];q->Visible(false);q->active=false;
 Actor *b = s->b;
 CModelData *restoredModel = savedModel;
 b->Visible(true);
 b->model = restoredModel;
 Actor *enabledActor = s->b;
 enabledActor->Enable(true);
 enabledActor->SetActive(true);
 SetMotion__13CBaseModelObjP11CMotionData(s->b,motions[43]);DeleteLocus__6CLocusi(locus,0);
 switch(s->type){case 5:s->a->SetExtra(motions[49]);break;case 10:s->a->SetExtra(motions[50]);break;case 16:s->a->SetExtra(motions[52]);break;case 13:s->a->SetExtra(motions[51]);break;case 4:s->a->SetExtra(motions[54]);break;case 20:s->a->SetExtra(motions[55]);break;case 11:s->a->SetExtra(motions[56]);break;case 21:s->a->SetExtra(motions[57]);break;case 19:s->a->SetExtra(motions[58]);break;case 15:s->a->SetExtra(motions[59]);break;case 0:case 6:case 8:case 24:case 25:case 27:s->a->SetExtra(motions[47]);break;default:s->a->SetExtra(motions[48]);break;}break;}
 }tick=0;}
 Update__10CBaseScene(s);
 switch(s->phase){case 0:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,motions[37],tick);break;case 1:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,motions[40],tick);break;case 2:SetCamera__7CCameraR7CVectorT1f(camera,p,at,0);break;case 3:SetCameraMotion__13CSceneManagerP11CMotionDatai(s,motions[45],tick);break;}
 if(s->phase==2&&tick>=5){Vector p0,p1;p0.y=10;p0.x=p0.z=p1.x=p1.z=0;p0.w=p1.w=1;p1.y=tick*4.0f/29.0f;SetLocusEdgePosition__6CLocusiPfT2(locus,0,&p0,&p1);Vector pos;GetWeaponPosition__6CLocusiPf(locus,0,&pos);CreateSun__9CEffect3DPf(effect3d,&pos);Color sc=white;SetSunColor__9CEffect3DPUc(effect3d,&sc);if(tick==15)SetPlane__9CEffect3DPfiP13CBaseModelObj(effect3d,&pos,0,0);}
 effect3d->Update();locus->Update();effect2d->Update();tick++;if(s->phase==0&&tick==SCENE03_ACT_TICK)s->a->SetExtra(motions[46]);
 if (s->phase == 3 && tick == s->finish) return 0;
 return 1;
}
