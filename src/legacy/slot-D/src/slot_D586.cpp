struct ModelHeader251{char pad0[16];int bones;};
struct MotionHeader251{char pad0[28];int frames;};
struct ModelData251{ModelHeader251*data;};
struct MotionData251{MotionHeader251*data;};
struct Motion251{MotionData251*data;int first,end,current;void Assign(MotionData251*m){data=m;if(m){int last=m->data->frames-1;current=0;first=0;end=last;}}};
struct Actor251;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct BaseObj251{char dw2_a0[0] __attribute__((aligned(16)));char pad0[86];unsigned char visible,pad1,draw;char pad2[3];virtual~BaseObj251();void Visible(bool b){visible=b;}};
struct Actor251:BaseObj251{char pad2[128];Actor251*parent;int bone;Motion251 motion;char pad3[48];ModelData251*model;int pad4;bool active;char pad5[56];void Attach(Actor251*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData251*p){model=p;}void Show(bool b){visible=b;active=b;}void Enable(bool b){draw=b;active=b;}};
#else
struct BaseObj251{char pad0[86];unsigned char visible,pad1,draw;char pad2[3];virtual~BaseObj251();void Visible(bool b){visible=b;}};
struct Actor251:BaseObj251{char pad2[128];Actor251*parent;int bone;Motion251 motion;char pad3[28];ModelData251*model;int pad4;bool active;char pad5[32];void Attach(Actor251*p,int n){parent=p;bone=n;}void Detach(){parent=0;}void SetActive(bool b){active=b;}void SetModel(ModelData251*p){model=p;}void Show(bool b){visible=b;active=b;}void Enable(bool b){draw=b;active=b;}};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Cloth251{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad[92]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); void *dw2_p60[4098]; char dw2_pad_4068[4]; void *dw2_p406c[4098]; char dw2_pad_8074[4]; void *dw2_p8078[4]; char dw2_pad_8088[4]; void *dw2_p808c[2]; char dw2_pad_8094[4]; void *dw2_p8098[2]; char dw2_pad_80a0[4]; char dw2_a80a4[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 8 : 1))); char dw2_pad_80a4[12];bool reset;};
#else
struct Cloth251{char pad[0x80b0];bool reset;};
#endif
struct Human251:Actor251{Motion251 secondary;Actor251 weapon[2];int pad6;Cloth251*cloth[4];int count;void ResetCloth(){int n=count;if(n>0){Cloth251**p=cloth;do{(*p++)->reset=true;}while(--n);}}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct Scene251{void*unknown;Human251*actors[3];Actor251*others[12];};
#else
struct Scene251{int unknown;Human251*actors[3];Actor251*others[12];};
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
extern "C" void SetupCut5__8CScene08(Scene251*s){
 for(int i=0;i<3;i++){s->actors[i]->Visible(i==2);s->actors[i]->Enable(i==2);s->actors[i]->ResetCloth();}
 InitClothActivity__FiRCQ22CUt9CPtrArray2Z9CClothObji4096(20,_10CBaseScene$m_clothArray);
 SetMotion__13CBaseModelObjP11CMotionData(s->actors[2],_13CSceneManager$m_motionArray[218]);
 Human251*a=s->actors[2];ModelData251*model=_13CSceneManager$m_modelArray[47];MotionData251*motionLeft=_13CSceneManager$m_motionArray[181],*motionRight=_13CSceneManager$m_motionArray[180];
 int left=25,right=16;bool small=a->model->data->bones<33;if(small)left=18;if(!small)right=23;
 Attach251(a,model,motionLeft,left);
 Attach389(a,model,motionRight,right);
}
