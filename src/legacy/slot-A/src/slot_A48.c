struct Model {char pad[14];unsigned short id;};struct Data {int a;struct Model *model;};
struct Actor {char pad[84];unsigned short id;unsigned char flag86;char b;unsigned char flag88;char c[187];struct Data *data;int unused;int mode;};
struct Scene {int a;struct Actor *actor;};
extern void *locus,*effect2d,*effect3d;
extern struct Actor *soldiers[4096];extern struct Data *models[6];
extern void ClearLocus__6CLocus(void*),ClearFrameBuffEffect__9CEffect2D(void*),ClearParticle__9CEffect3D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
void Finish__8CScene05(struct Scene *s){int i;struct Actor *a=s->actor,*p;a->flag86=0;p=s->actor;p->mode=0;p->flag88=0;for(i=0;i<6;i++){struct Actor *a=soldiers[i],*p,*target;struct Data *d,*next;a->flag86=0;p=soldiers[i];d=models[i];p->flag88=0;p->data=d;p->mode=0;next=models[i];target=soldiers[i];target->id=next->model->id;}ClearParticle__9CEffect3D(effect3d);ClearLocus__6CLocus(locus);ClearFrameBuffEffect__9CEffect2D(effect2d);FinishStage__2SRv();scene_trace("(Scene05::Finish) ... OK\n");}
