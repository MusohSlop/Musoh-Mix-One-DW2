#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
/* (active: the motion info's data pointer, 0x140 -> 0x190) */
struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xfb]; int mode; char tail[0x38];void *active; };
struct Scene { void *a; struct Actor *actors[3];struct Actor *others[12]; };
#else
struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xc3]; int mode; char tail[32];int active; };
struct Scene { int a; struct Actor *actors[3];struct Actor *others[12]; };
#endif
extern void *locus,*effect2d,*effect3d;
extern void DeleteLocus__6CLocusi(void*,int),ClearLocus__6CLocus(void*),ClearFrameBuffEffect__9CEffect2D(void*),ClearParticle__9CEffect3D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
struct Sprite {char pad[248];int flag;};struct SpriteManager {char pad[0x8010];struct Sprite *first;};extern struct SpriteManager *spriteManager;extern struct Actor *cloth[4096];extern int tiger;extern void g_SetBlurPCRTC__Fi(int),SetSize__7CSpriteff(struct Sprite*,float,float),SetPosition__7CSpriteff(struct Sprite*,float,float),Activate__9CClothObjb(struct Actor*,int);
#else
struct Sprite {char pad[248];int flag;};struct SpriteManager {char pad[0x400c];struct Sprite *first;};extern struct SpriteManager *spriteManager;extern struct Actor *cloth[4096];extern int tiger;extern void g_SetBlurPCRTC__Fi(int),SetSize__7CSpriteff(struct Sprite*,float,float),SetPosition__7CSpriteff(struct Sprite*,float,float),Activate__9CClothObjb(struct Actor*,int);
#endif
void Finish__8CScene09(struct Scene *s){int i;for(i=0;i<3;i++){struct Actor *a=s->actors[i],*p;a->flag86=0;p=s->actors[i];p->mode=0;}s->actors[1]->active=0;s->actors[2]->active=0;ClearLocus__6CLocus(locus);Activate__9CClothObjb(cloth[0],0);cloth[0]->flag86=0;scene_trace("(Scene09::Finish) ... OK\n");}
