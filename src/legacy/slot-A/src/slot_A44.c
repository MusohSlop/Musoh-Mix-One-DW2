struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xc3]; int mode; };
struct Scene { int a; struct Actor *actors[3];struct Actor *others[12]; };
extern void *locus,*effect2d,*effect3d;
extern void DeleteLocus__6CLocusi(void*,int),ClearLocus__6CLocus(void*),ClearFrameBuffEffect__9CEffect2D(void*),ClearParticle__9CEffect3D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
void Finish__8CScene02(struct Scene *s){struct Actor *a=s->actors[0],*p,*b,*q;int i;a->flag86=0;p=s->actors[0];p->flag88=0;p->mode=0;b=s->actors[1];b->flag86=0;q=s->actors[1];q->mode=0;q->flag88=0;for(i=0;i<4;i++)DeleteLocus__6CLocusi(locus,i);ClearLocus__6CLocus(locus);ClearParticle__9CEffect3D(effect3d);ClearFrameBuffEffect__9CEffect2D(effect2d);FinishStage__2SRv();scene_trace("(CScene02::Finish) ... OK\n");}
