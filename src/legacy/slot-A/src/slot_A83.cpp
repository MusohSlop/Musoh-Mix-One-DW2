extern "C" {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): the actor's mode (CBaseModelObj's active flag) at 0x154; the scene's first word is its vtable pointer */
struct Actor {char pad[86];unsigned char flag86;char pad2;unsigned char flag88;char pad3[251];bool mode;};
struct Scene {void *unknown;struct Actor *heroes[7],*soldiers[20];int flag;};
#else
struct Actor {char pad[86];unsigned char flag86;char pad2;unsigned char flag88;char pad3[195];bool mode;};
struct Scene {int unknown;struct Actor *heroes[7],*soldiers[20];int flag;};
#endif
extern struct Actor *horses[4096];extern int nMaxSoldier,bGrayStart;extern float g_fPI;
extern void *locus,*effect2d,*effect3d;
extern void AttachHorse__9CHumanObjP9CHorseObj(struct Actor*,void*),RotateX__7CMatrixf(struct Actor*,float),ClearLocus__6CLocus(void*),ClearParticle__9CEffect3D(void*),ClearFrameBuffEffect__9CEffect2D(void*),FinishStage__2SRv(void),scene_trace(const char*,...);
void Finish__8CScene07(struct Scene *s){int i,j;for(i=0;i<7;i++){struct Actor *p,*h;s->heroes[i]->flag86=0;p=s->heroes[i];p->flag88=0;p->mode=0;AttachHorse__9CHumanObjP9CHorseObj(s->heroes[i],0);RotateX__7CMatrixf(s->heroes[i],g_fPI);h=horses[i];h->flag86=0;h->mode=0;h->flag88=0;}for(j=0;j<nMaxSoldier;j++){struct Actor *p,*h;s->soldiers[j]->flag86=0;p=s->soldiers[j];p->flag88=0;p->mode=0;AttachHorse__9CHumanObjP9CHorseObj(s->soldiers[j],0);RotateX__7CMatrixf(s->soldiers[j],g_fPI);h=horses[j+7];h->flag86=0;h->mode=0;}ClearParticle__9CEffect3D(effect3d);ClearLocus__6CLocus(locus);FinishStage__2SRv();s->flag=0;ClearFrameBuffEffect__9CEffect2D(effect2d);bGrayStart=0;scene_trace("(Scene07::Finish) ... OK\n");}

}
