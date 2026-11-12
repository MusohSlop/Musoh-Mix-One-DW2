struct Actor { char a[0x56]; unsigned char flag86; char b; unsigned char flag88; char c[0xc3]; int mode; char tail[32];int active; };
struct Scene { int a; struct Actor *actors[3];struct Actor *others[12]; };
extern void *locus,*effect2d,*effect3d;
extern void DeleteLocus__6CLocusi(void*,int),ClearLocus__6CLocus(void*),ClearFrameBuffEffect__9CEffect2D(void*),ClearParticle__9CEffect3D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
struct Sprite {char pad[248];int flag;};struct SpriteManager {char pad[0x400c];struct Sprite *first;};extern struct SpriteManager *spriteManager;extern struct Actor *cloth[4096];extern int tiger;extern void g_SetBlurPCRTC__Fi(int),SetSize__7CSpriteff(struct Sprite*,float,float),SetPosition__7CSpriteff(struct Sprite*,float,float),Activate__9CClothObjb(struct Actor*,int);
void Finish__8CScene09(struct Scene *s){int i;for(i=0;i<3;i++){struct Actor *a=s->actors[i],*p;a->flag86=0;p=s->actors[i];p->mode=0;}s->actors[1]->active=0;s->actors[2]->active=0;ClearLocus__6CLocus(locus);Activate__9CClothObjb(cloth[0],0);cloth[0]->flag86=0;scene_trace("(Scene09::Finish) ... OK\n");}
