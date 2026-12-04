typedef unsigned int u32;
extern u32 *SetZBuffGSReg__9CEffect3DPUi(void*,u32*),*SetAlphaGSReg__9CEffect3DPUi(void*,u32*),*AddIndeliblePacket__9CEffect3DPUiP15CTextureManager(void*,u32*,void*),*AddPlanePacket__9CEffect3DPUiP15CTextureManager(void*,u32*,void*),*AddChunk__15CTextureManagerPUiii(void*,u32*,int,int),*AddDustPacket__9CEffect3DPUi(void*,u32*),*AddSparkPacket__9CEffect3DPUi(void*,u32*),*AddSunPacket__9CEffect3DPUiP15CTextureManager(void*,u32*,void*),*ResetAlphaGSReg__9CEffect3DPUi(void*,u32*),*AddSmokePacket__9CEffect3DPUi(void*,u32*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_native.h"
#endif
u32*AddChunkAlphaPacket__9CEffect3DPUiP15CTextureManager(char*s,u32*p,void*t){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
if(dw2_scene_on())p=dw2_scene_start(p,0x2000);   /* PC: ParticleVu1 started as a scene job */
#else
{*p++=0x10000000;*p++=0;*p++=0;*p++=0x14000400;}
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
p=SetZBuffGSReg__9CEffect3DPUi(s,p);p=SetAlphaGSReg__9CEffect3DPUi(s,p);p=AddIndeliblePacket__9CEffect3DPUiP15CTextureManager(s,p,t);p=AddPlanePacket__9CEffect3DPUiP15CTextureManager(s,p,t);p=AddChunk__15CTextureManagerPUiii(t,p,18,0);p=AddDustPacket__9CEffect3DPUi(s,p);{int textures[2]={20,18};p=AddChunk__15CTextureManagerPUiii(t,p,textures[(unsigned char)s[9728]],0);}p=AddSparkPacket__9CEffect3DPUi(s,p);p=AddSunPacket__9CEffect3DPUiP15CTextureManager(s,p,t);p=ResetAlphaGSReg__9CEffect3DPUi(s,p);p=AddChunk__15CTextureManagerPUiii(t,p,15,0);return AddSmokePacket__9CEffect3DPUi(s,p);}
#else
p=SetZBuffGSReg__9CEffect3DPUi(s,p);p=SetAlphaGSReg__9CEffect3DPUi(s,p);p=AddIndeliblePacket__9CEffect3DPUiP15CTextureManager(s,p,t);p=AddPlanePacket__9CEffect3DPUiP15CTextureManager(s,p,t);p=AddChunk__15CTextureManagerPUiii(t,p,18,0);p=AddDustPacket__9CEffect3DPUi(s,p);{int textures[2]={20,18};p=AddChunk__15CTextureManagerPUiii(t,p,textures[(unsigned char)s[9712]],0);}p=AddSparkPacket__9CEffect3DPUi(s,p);p=AddSunPacket__9CEffect3DPUiP15CTextureManager(s,p,t);p=ResetAlphaGSReg__9CEffect3DPUi(s,p);p=AddChunk__15CTextureManagerPUiii(t,p,15,0);return AddSmokePacket__9CEffect3DPUi(s,p);}
#endif
