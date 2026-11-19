class CModelData;
struct Obj {char pad[92];virtual ~Obj();virtual void Update();};
struct Header {char pad[28];int frames;};
struct Motion {Header* header;};
struct MotionState {Motion* data;int current,end,other;void Start(Motion*m){data=m;int last=m->header->frames-1;other=0;current=0;end=last;}void Set(Motion*m){data=m;if(m){int last=m->header->frames-1;other=0;current=0;end=last;}}};
struct Model {char pad[0x80b0];bool active;};
struct Matrix247{float values[16];};
struct Vector247{float x,y,z,w;};
struct BaseObj247{Matrix247 root;Vector247 position;float scale;short texture;unsigned char visible,active,enabled;char pad[3];virtual~BaseObj247();void Visible(bool b){visible=b;}void Enable(bool b){enabled=b;}};
struct PrimaryMotion247{Motion*data;int first,last,counter;};
struct MatrixSet247{Matrix247 local,related,world;};
struct BaseMatrix247{Matrix247 matrix;Vector247 vector;};
struct BaseModel247:BaseObj247{Matrix247 world[2];BaseModel247*parent;int bone;PrimaryMotion247 primary,previous;MatrixSet247*matrices[2];BaseMatrix247*base;CModelData*model;int current;bool active;virtual~BaseModel247();void SetActive(bool b){active=b;}BaseModel247&ExchangeModel(CModelData*&previous,CModelData*replacement){previous=model;model=replacement;return*this;}};
struct Part:BaseModel247{char lightTail[32];};
struct Actor:Part{MotionState motion;Part sub[2];int pad976;Model*models[4];int count;void SetExtra(Motion*m){motion.data=m;if(m)motion.Start(m);}};
class CScene03 { public: int unknown,phase,deadlines[3],finish,type;Actor*a,*b;int Update(); };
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
void SetStageVisible__2SRb(bool);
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
 if(s->type==20||s->type==4)SetMotion__13CBaseModelObjP11CMotionData(s->a,motions[53]);else SetMotion__13CBaseModelObjP11CMotionData(s->a,motions[42]);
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
 effect3d->Update();locus->Update();effect2d->Update();tick++;if(s->phase==0&&tick==64)s->a->SetExtra(motions[46]);
 if (s->phase == 3 && tick == s->finish) return 0;
 return 1;
}
