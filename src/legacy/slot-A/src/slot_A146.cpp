struct MotionState{int pad[2],current,end;};
struct Obj{char pad[92];virtual ~Obj();virtual void Update();};
struct Actor:Obj{char pad2[136];MotionState motion;char pad3[36];bool active;};
struct Scene{int unknown;Actor*actor;};
extern Obj*effect2d,*effect3d,*locus;
extern void*cameraMotion;
extern int tick,clock01;
extern "C" int Update__10CBaseScene(Scene*);
extern "C" void SetFade__9CEffect2Di(Obj*,int),SetCameraMotion__13CSceneManagerP11CMotionDatai(Scene*,void*,int);
extern "C" int Update__8CScene01(Scene*s){if(clock01==0)SetFade__9CEffect2Di(effect2d,2);if(clock01<30){s->actor->active=(clock01==0);tick=0;}else s->actor->active=true;Update__10CBaseScene(s);SetCameraMotion__13CSceneManagerP11CMotionDatai(s,cameraMotion,tick);effect3d->Update();effect2d->Update();locus->Update();clock01++;if(clock01>=31)tick++;MotionState*m=&s->actor->motion;if(m->end==m->current){clock01=0;return 0;}return 1;}
