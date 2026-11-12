typedef unsigned int u32;typedef unsigned long long u64;
static inline void dma(u32*&p){p[0]=0x10000002;p[1]=0;p+=2;}
static inline void fog(u32*&p,u64 color){p[0]=0;p[1]=0x50000002;u64*q=(u64*)(p+2);*q++=0x1000000000008001ULL;*q++=14;*q++=color;*q++=61;p=(u32*)q;}
extern "C" u32*SetupFogColor__2PUPUiUcUcUc(u32*p,unsigned char r,unsigned char g,unsigned char b){u64 color=(u64)r|((u64)g<<8)|((u64)b<<16);dma(p);fog(p,color);return p;}
