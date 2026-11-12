extern int fptosi(float);
struct Display {unsigned int width,pixelHeight;char pad[12];float height;};
struct Effect {char p[123];unsigned char alpha;};
extern struct Display *g_pDisplayInfo;
extern unsigned int _nActiveBuff;
extern unsigned int *ChangeFrameBuff__9CEffect2DPUiUi(struct Effect *,unsigned int *,unsigned int);
extern unsigned int *SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(struct Effect *,unsigned int *,unsigned int,int,int,int,int,unsigned int,unsigned int);
extern unsigned int uiUV[4];
unsigned int *AddFrameBuffEffectDefocus__9CEffect2DPUi(struct Effect *s,unsigned int *p){p=ChangeFrameBuff__9CEffect2DPUiUi(s,p,0x1a4000);p=SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,_nActiveBuff,0,0,-160,-56,fptosi(g_pDisplayInfo->height),128);uiUV[2]=480;uiUV[3]=168;p=ChangeFrameBuff__9CEffect2DPUiUi(s,p,_nActiveBuff);p=SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,0x1a4000,0,0,0,0,8192,128);p=SetFrameBuffSpr__9CEffect2DPUiUiiiiiUiUi(s,p,0x1a4000,0,0,0,0,24576,96);uiUV[2]=g_pDisplayInfo->width;uiUV[3]=g_pDisplayInfo->pixelHeight;return p;}
