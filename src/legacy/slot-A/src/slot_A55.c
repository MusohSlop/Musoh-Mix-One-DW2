extern int fptosi(float);
struct Display {char p[20];float height;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Effect {char p[139];unsigned char alpha;int unused;int scale;};
#else
struct Effect {char p[123];unsigned char alpha;int unused;int scale;};
#endif
extern struct Display *g_pDisplayInfo;
extern unsigned int _nActiveBuff;
extern unsigned int *ChangeFrameBuff__9CEffect2DPUiUi(struct Effect *,unsigned int *,unsigned int);
extern unsigned int *SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(struct Effect *,unsigned int *,unsigned int,int,int,int,int,unsigned int,unsigned int);
unsigned int *AddFrameBuffEffectShake__9CEffect2DPUi(struct Effect *s,unsigned int *p){p=SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,_nActiveBuff,2,1,-2,-1,fptosi(g_pDisplayInfo->height),32);return SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,_nActiveBuff,-2,-1,2,1,fptosi(g_pDisplayInfo->height),64);}
unsigned int *AddFrameBuffEffectScale__9CEffect2DPUi(struct Effect *s,unsigned int *p){int i;for(i=0;i<s->scale;i++){int negative=-i;int height=fptosi(g_pDisplayInfo->height);p=SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,_nActiveBuff,negative,negative,i,i,height,32);}return p;}
