extern int fptosi(float);
struct Display {char p[20];float height;};
struct Effect {char p[123];unsigned char alpha;};
extern struct Display *g_pDisplayInfo;
extern unsigned int _nActiveBuff;
extern unsigned int *ChangeFrameBuff__9CEffect2DPUiUi(struct Effect *,unsigned int *,unsigned int);
extern unsigned int *SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(struct Effect *,unsigned int *,unsigned int,int,int,int,int,unsigned int,unsigned int);
unsigned int *AddFrameBuffEffectSave__9CEffect2DPUi(struct Effect *s,unsigned int *p){p=ChangeFrameBuff__9CEffect2DPUiUi(s,p,0x1a4000);p=SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,_nActiveBuff,0,0,0,0,fptosi(g_pDisplayInfo->height),128);return ChangeFrameBuff__9CEffect2DPUiUi(s,p,_nActiveBuff);}
unsigned int *AddFrameBuffEffectLoad__9CEffect2DPUi(struct Effect *s,unsigned int *p){return SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,0x1a4000,0,0,0,0,fptosi(g_pDisplayInfo->height),s->alpha);}
