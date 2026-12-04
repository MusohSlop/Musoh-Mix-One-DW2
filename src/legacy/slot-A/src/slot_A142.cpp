struct VEntry {short delta;unsigned short unused;void (*fn)(void*);};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor (CBaseModelObj, CLightModelObj: 0x190 bytes on x86-64) at its x86-64 offsets: parent 0xf0,
   the motion 0x100 (24 bytes), the model 0x148, active 0x154; the pads cover the previous motion, the matrices
   and the light model's pointers (tools/pc_port/m64_views.py) */
struct MotionState{void*pad0;int pad1,current,end;};
struct ActorBase {char dw2_a0[0] __attribute__((aligned(16)));char pad[92];virtual ~ActorBase();virtual void Update();};
struct Actor : ActorBase {char pad2[144];struct MotionState motion;};
#else
struct MotionState{int pad[2],current,end;};
struct ActorBase {char pad[92];virtual ~ActorBase();virtual void Update();};
struct Actor : ActorBase {char pad2[136];struct MotionState motion;};
#endif
struct Scene {int unknown;struct Actor *actor;};
struct Color {unsigned char r,g,b,a;};
extern struct Actor *cloth[4096];extern void *motions[512];extern int tick;extern unsigned int fade;
extern "C" int Update__10CBaseScene(struct Scene *);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(struct Scene *,void *,int);
extern "C" int Update__8CScene09(struct Scene *s){struct Actor *a;struct VEntry *v;Update__10CBaseScene(s);cloth[0]->Update();SetCameraMotion__13CSceneManagerP11CMotionDatai(s,motions[234],tick);if(tick>=31){if(((unsigned char*)&fade)[3])((unsigned char*)&fade)[3]--;}{struct MotionState *m=&s->actor->motion;tick++;return m->end!=m->current;}}
