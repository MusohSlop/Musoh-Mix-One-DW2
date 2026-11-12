typedef unsigned int u32;typedef unsigned long long u64;typedef unsigned char u8;
struct Display{char pad[20];float z;};
extern "C" struct Display*g_pDisplayInfo;
extern "C" int uiBordPos[2][2],uiFlushUV[2][2],_nHalfOffset;
extern "C" u32 fptoui(float);
extern "C" u32*AddNormalSpr__9CEffect2DPUiPUci(void*s,u32*p,u8*rgba,int alpha){u32 z=fptoui(g_pDisplayInfo->z);int i;*p++=0x10000006;*p++=0;*p++=0x13000000;*p++=0x50000006;{u64*q=(u64*)p;if(alpha)*q++=0x50ab400000008001ULL;else *q++=0x5023400000008001ULL;*q++=0x43431;p=(u32*)q;}*p++=rgba[0];*p++=rgba[1];*p++=rgba[2];*p++=rgba[3];for(i=0;i<2;i++){*p++=uiFlushUV[i][0]<<4;*p++=uiFlushUV[i][1]<<4;*p++=0;*p++=0;*p++=uiBordPos[i][0]<<4;*p++=(uiBordPos[i][1]<<4)-_nHalfOffset;*p++=z;*p++=0;}return p;}
