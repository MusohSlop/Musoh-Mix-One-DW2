typedef unsigned int u32;
extern "C" {extern u32 _2PU$g_disableAlphaEnv[8],_2PU$g_setupShadow[16];}
static inline void ref(u32*&p,u32*data,u32 size){p[0]=0x40000000|size;p[1]=(u32)data;p+=2;}
static inline void direct(u32*&p,u32 size){p[1]=0x50000000|size;p[0]=0;p+=2;}
extern "C" u32*DisableAlphaBlend__2PUPUi(u32*p){ref(p,_2PU$g_disableAlphaEnv,2);direct(p,2);return p;}
extern "C" u32*SetupShadow__2PUPUi(u32*p){ref(p,_2PU$g_setupShadow,4);direct(p,4);return p;}
