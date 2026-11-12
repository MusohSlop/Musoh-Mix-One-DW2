extern int fptosi(float);
struct Display {char p[20];float height;};
struct Effect {char p[123];unsigned char alpha;int unused;int scale;};
extern struct Display *g_pDisplayInfo;
extern unsigned int _nActiveBuff;
extern unsigned int *ChangeFrameBuff__9CEffect2DPUiUi(struct Effect *,unsigned int *,unsigned int);
extern unsigned int *SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(struct Effect *,unsigned int *,unsigned int,int,int,int,int,unsigned int,unsigned int);
unsigned int *AddFrameBuffEffectShake__9CEffect2DPUi(struct Effect *s,unsigned int *p){p=SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,_nActiveBuff,2,1,-2,-1,fptosi(g_pDisplayInfo->height),32);return SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,_nActiveBuff,-2,-1,2,1,fptosi(g_pDisplayInfo->height),64);}
unsigned int *AddFrameBuffEffectScale__9CEffect2DPUi(struct Effect *s,unsigned int *p){int i;for(i=0;i<s->scale;i++){int negative=-i;int height=fptosi(g_pDisplayInfo->height);p=SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,_nActiveBuff,negative,negative,i,i,height,32);}return p;}
