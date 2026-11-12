typedef unsigned int u32;typedef unsigned long long u64;
struct Display{char pad[20];float z;};
extern "C" struct Display*g_pDisplayInfo;
extern "C" int uiMaskTop[2][2],uiMaskBottom[2][2],_nHalfOffset;
extern "C" u32 fptoui(float);
extern "C" u32*AddMaskSpr__9CEffect2DPUi(void*s,u32*p){u32 z=fptoui(g_pDisplayInfo->z);int i;
*p++=0x10000004;*p++=0;*p++=0x13000000;*p++=0x50000004;{u64*q=(u64*)p;*q++=0x3003400000008001ULL;*q++=0x441;p=(u32*)q;}*p++=0;*p++=0;*p++=0;*p++=128;for(i=0;i<2;i++){*p++=uiMaskTop[i][0]<<4;*p++=(uiMaskTop[i][1]<<4)-_nHalfOffset;*p++=z;*p++=0;}
*p++=0x10000004;*p++=0;*p++=0x13000000;*p++=0x50000004;{u64*q=(u64*)p;*q++=0x3003400000008001ULL;*q++=0x441;p=(u32*)q;}*p++=0;*p++=0;*p++=0;*p++=128;for(i=0;i<2;i++){*p++=uiMaskBottom[i][0]<<4;*p++=(uiMaskBottom[i][1]<<4)-_nHalfOffset;*p++=z;*p++=0;}return p;}
