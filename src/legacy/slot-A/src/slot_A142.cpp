struct VEntry {short delta;unsigned short unused;void (*fn)(void*);};
struct MotionState{int pad[2],current,end;};
struct ActorBase {char pad[92];virtual ~ActorBase();virtual void Update();};
struct Actor : ActorBase {char pad2[136];struct MotionState motion;};
struct Scene {int unknown;struct Actor *actor;};
struct Color {unsigned char r,g,b,a;};
extern struct Actor *cloth[4096];extern void *motions[512];extern int tick;extern unsigned int fade;
extern "C" int Update__10CBaseScene(struct Scene *);
extern "C" void SetCameraMotion__13CSceneManagerP11CMotionDatai(struct Scene *,void *,int);
extern "C" int Update__8CScene09(struct Scene *s){struct Actor *a;struct VEntry *v;Update__10CBaseScene(s);cloth[0]->Update();SetCameraMotion__13CSceneManagerP11CMotionDatai(s,motions[234],tick);if(tick>=31){if(((unsigned char*)&fade)[3])((unsigned char*)&fade)[3]--;}{struct MotionState *m=&s->actor->motion;tick++;return m->end!=m->current;}}
