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
void Finish__8CScene06(struct Scene *s){struct Sprite *sp;struct Actor *a;spriteManager->first->flag=0;a=s->actors[0];a->flag86=0;s->actors[0]->mode=0;DeleteLocus__6CLocusi(locus,0);ClearLocus__6CLocus(locus);ClearParticle__9CEffect3D(effect3d);tiger=0;ClearFrameBuffEffect__9CEffect2D(effect2d);g_SetBlurPCRTC__Fi(0);sp=spriteManager->first;SetSize__7CSpriteff(sp,640.0f,224.0f);SetPosition__7CSpriteff(sp,0.0f,0.0f);Activate__9CClothObjb(cloth[0],0);scene_trace("(Scene06::Finish) ... OK\n");}
