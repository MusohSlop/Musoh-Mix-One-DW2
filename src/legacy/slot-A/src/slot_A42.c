#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xfb]; int mode; };
struct Scene { void *a;int mode;char b[20];struct Actor *actor,*other; };
#else
struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xc3]; int mode; };
struct Scene { int a,mode;char b[20];struct Actor *actor,*other; };
#endif
extern void *locus,*effect2d,*effect3d;
extern void DeleteLocus__6CLocusi(void*,int),ClearLocus__6CLocus(void*),ClearFrameBuffEffect__9CEffect2D(void*),ClearParticle__9CEffect3D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
void Finish__8CScene03(struct Scene *s){struct Actor *a=s->actor,*p,*q,*b;a->flag86=0;p=s->actor;p->flag88=0;p->mode=0;b=s->other;b->flag86=0;q=s->other;q->flag88=0;s->mode=0;q->mode=0;ClearParticle__9CEffect3D(effect3d);DeleteLocus__6CLocusi(locus,0);ClearLocus__6CLocus(locus);ClearFrameBuffEffect__9CEffect2D(effect2d);FinishStage__2SRv();scene_trace("(Scene03::Finish) ... OK\n");}
