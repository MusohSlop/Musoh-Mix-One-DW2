#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_setprim_rec.h"
#endif
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
typedef unsigned char u8;
typedef struct {u8 pad[24];u8*data;u8 pad2[10];signed char active;u8 tail[8633];} Model;
extern Model*gDData;
extern u8 gVif1Packet[64],gDispShadowHead[64];
extern void sceVif1PkRef(void*,void*,int,int,int,int),DispShadow(float*,void*,float,float),DispShadow2(float*,void*,float,float);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void disp_shadows(void){float pos[4];int i;Model*p;d2s_ref_env(gVif1Packet+DW2_FRAME_PARITY*32,gDispShadowHead,2);p=gDData;for(i=0;i<28;i++,p++){if(p->active){u8*d=p->data;if(!*(int*)(d+56)){pos[0]=*(float*)(d+336);pos[1]=*(float*)(d+392);pos[2]=*(float*)(d+344);DispShadow(pos,(u8*)p+64,*(float*)(d+440),*(float*)(d+68));}}}for(i=0;i<28;i++,p++){if(p->active){u8*d=p->data;pos[0]=*(float*)(d+336);pos[1]=*(float*)(d+392);pos[2]=*(float*)(d+344);DispShadow2(pos,(u8*)p+64,*(float*)(d+440),*(float*)(d+68));}}}
#else
void disp_shadows(void){float pos[4];int i;Model*p;sceVif1PkRef(gVif1Packet+DW2_FRAME_PARITY*32,gDispShadowHead,4,0,0,0);p=gDData;for(i=0;i<28;i++,p++){if(p->active){u8*d=p->data;if(!*(int*)(d+56)){pos[0]=*(float*)(d+336);pos[1]=*(float*)(d+392);pos[2]=*(float*)(d+344);DispShadow(pos,(u8*)p+64,*(float*)(d+440),*(float*)(d+68));}}}for(i=0;i<28;i++,p++){if(p->active){u8*d=p->data;pos[0]=*(float*)(d+336);pos[1]=*(float*)(d+392);pos[2]=*(float*)(d+344);DispShadow2(pos,(u8*)p+64,*(float*)(d+440),*(float*)(d+68));}}}
#endif
