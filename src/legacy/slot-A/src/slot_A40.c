#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xfb]; int mode; };
struct Scene { void *a; struct Actor *actor; };
#else
struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xc3]; int mode; };
struct Scene { int a; struct Actor *actor; };
#endif
extern void *locus,*effect2d,*effect3d;
extern void DeleteLocus__6CLocusi(void*,int),ClearLocus__6CLocus(void*),ClearFrameBuffEffect__9CEffect2D(void*),ClearParticle__9CEffect3D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
void Finish__8CScene01(struct Scene *s){struct Actor *p;s->actor->flag86=0;p=s->actor;p->flag88=0;p->mode=0;DeleteLocus__6CLocusi(locus,0);DeleteLocus__6CLocusi(locus,1);ClearLocus__6CLocus(locus);ClearFrameBuffEffect__9CEffect2D(effect2d);ClearParticle__9CEffect3D(effect3d);FinishStage__2SRv();scene_trace("(Scene01::Finish) ... OK\n");}
