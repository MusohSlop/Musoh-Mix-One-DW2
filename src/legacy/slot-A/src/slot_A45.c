extern int flag10;
struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xc3]; int mode; };
struct Scene { int a; struct Actor *actors[3];struct Actor *others[12]; };
extern void *locus,*effect2d,*effect3d;
extern void DeleteLocus__6CLocusi(void*,int),ClearLocus__6CLocus(void*),ClearFrameBuffEffect__9CEffect2D(void*),ClearParticle__9CEffect3D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
void Finish__8CScene10(struct Scene *s){int i,j;struct Actor *p;for(i=0;i<3;i++){s->actors[i]->flag86=0;p=s->actors[i];p->mode=0;p->flag88=0;}for(j=0;j<6;j++)DeleteLocus__6CLocusi(locus,j);ClearLocus__6CLocus(locus);ClearParticle__9CEffect3D(effect3d);ClearFrameBuffEffect__9CEffect2D(effect2d);flag10=0;FinishStage__2SRv();scene_trace("(Scene10::Finish) ... OK\n");}
