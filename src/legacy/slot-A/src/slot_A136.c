struct Display{int width,height,cx,cy;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Effect{char pad[53368];void *state;char pad2[72];unsigned char flag;};
#else
struct Effect{char pad[52536];int state;char pad2[36];unsigned char flag;};
#endif
extern struct Display*g_pDisplayInfo;
extern unsigned *SetZTestGSReg__9CEffect3DPUi(void*,unsigned*),*ResetZTestGSReg__9CEffect3DPUi(void*,unsigned*),*_SetFlareScreenPacket__FPUiiiii(unsigned*,int,int,int,int),*_SetDazzleSprPacket__FPUii(unsigned*,int);
extern int fptosi(float);
static inline unsigned*Flare(unsigned*p,int kind,float x,float y,int a){int ix=fptosi(x);return _SetFlareScreenPacket__FPUiiiii(p,kind,ix,fptosi(y),a);}
unsigned*AddLenzFlarePacket__9CEffect3DPUiiii(struct Effect*s,unsigned*p,int x,int y,int a){float dx=(float)((g_pDisplayInfo->cx-x)*2)*0.0625f,dy=(float)((g_pDisplayInfo->cy-y)*2)*0.0625f;float px=(float)x-dx*2,py=(float)y-dy*2;int i;p=SetZTestGSReg__9CEffect3DPUi(s,p);for(i=0;i<16;i++){px+=dx;py+=dy;p=Flare(p,i%8,px,py,a);}if(!s->state||s->flag)p=_SetDazzleSprPacket__FPUii(p,a);return ResetZTestGSReg__9CEffect3DPUi(s,p);}
