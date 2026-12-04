extern "C" {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor's mode (CBaseModelObj's active flag) at 0x154; the scene's first word is its vtable pointer */
struct Actor {char pad[86];unsigned char flag86;char pad2;unsigned char flag88;char pad3[251];bool mode;};
struct Scene {void *unknown;struct Actor *hero,*other;int kind;};
#else
struct Actor {char pad[86];unsigned char flag86;char pad2;unsigned char flag88;char pad3[195];bool mode;};
struct Scene {int unknown;struct Actor *hero,*other;int kind;};
#endif
extern struct Actor *horses[4096],*soldiers[4096];extern int S04_SOLDIER_NUM;extern float g_fPI;
extern void *locus,*effect2d,*effect3d;
extern void AttachHorse__9CHumanObjP9CHorseObj(struct Actor*,void*),RotateX__7CMatrixf(struct Actor*,float),DeleteLocus__6CLocusi(void*,int),ClearLocus__6CLocus(void*),ClearParticle__9CEffect3D(void*),ClearFrameBuffEffect__9CEffect2D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
void Finish__8CScene04(struct Scene *s){struct Actor *p;int i,j;s->hero->flag86=0;p=s->hero;p->mode=0;if(s->kind!=13){struct Actor *h;AttachHorse__9CHumanObjP9CHorseObj(p,0);RotateX__7CMatrixf(s->hero,g_fPI);h=horses[0];h->flag86=0;h->mode=0;}s->other->flag86=0;struct Actor *other=s->other;other->mode=0;for(i=0;i<S04_SOLDIER_NUM;i++){soldiers[i]->flag86=0;struct Actor *unit=soldiers[i];unit->mode=0;}s->other->flag88=0;s->hero->flag88=0;for(j=0;j<S04_SOLDIER_NUM;j++)soldiers[j]->flag88=0;horses[0]->flag88=0;DeleteLocus__6CLocusi(locus,0);ClearLocus__6CLocus(locus);ClearParticle__9CEffect3D(effect3d);ClearFrameBuffEffect__9CEffect2D(effect2d);FinishStage__2SRv();scene_trace("(Scene04::Finish) ... OK\n");}

}
