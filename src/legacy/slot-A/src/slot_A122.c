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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
typedef struct {
    u8 pad[8];
    void *owner, *coord, *packet[2];
    u8 *data;
    void *model;
    u8 pad20[6];
    signed char active;
    u8 pad27[9];
    Dw2DisplayTail tail;
} Model;
DW2_DISPLAY_STRIDE(Model, Model);
DW2_DISPLAY_CHECK(ModelActive, DW2_DISPLAY_AT(Model, active, 0x26, 0x3e));
#else
typedef struct {u8 pad[24];u8*data;u8 pad2[10];signed char active;u8 tail[8633];} Model;
#endif
extern Model*gDData;
extern u8 gVif1Packet[64],gDispShadowHead[64];
extern void sceVif1PkRef(void*,void*,int,int,int,int),DispShadow(float*,void*,float,float),DispShadow2(float*,void*,float,float);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the frame's fields at their x86-64 offsets (021_frame.h Frame: rider 0x50, angle 0x64, pivot 0x180/0x188,
   ground_y 0x1b8, 0x1b8 at 0x1f0) and the display model's 0x40 at 0x60 (its 16-aligned 0x30) */
#define DW2_SHF(o) (__SIZEOF_POINTER__ == 4 ? (o) : (o) == 56 ? 0x50 : (o) == 68 ? 0x64 : (o) == 336 ? 0x180 : (o) == 344 ? 0x188 : (o) == 392 ? 0x1b8 : (o) == 440 ? 0x1f0 : (o) == 64 ? 0x60 : (o))
#include "disp_slots.h"     /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN) */
void disp_shadows(void){float pos[4];int i;Model*p;d2s_ref_env(gVif1Packet+DW2_FRAME_PARITY*32,gDispShadowHead,2);p=gDData;for(i=0;i<DISP_UNITS;i++,p++){if(p->active){u8*d=p->data;if(!*(__INTPTR_TYPE__*)(d+DW2_SHF(56))){pos[0]=*(float*)(d+DW2_SHF(336));pos[1]=*(float*)(d+DW2_SHF(392));pos[2]=*(float*)(d+DW2_SHF(344));DispShadow(pos,(u8*)p+DW2_SHF(64),*(float*)(d+DW2_SHF(440)),*(float*)(d+DW2_SHF(68)));}}}for(i=0;i<DISP_UNITS;i++,p++){if(p->active){u8*d=p->data;pos[0]=*(float*)(d+DW2_SHF(336));pos[1]=*(float*)(d+DW2_SHF(392));pos[2]=*(float*)(d+DW2_SHF(344));DispShadow2(pos,(u8*)p+DW2_SHF(64),*(float*)(d+DW2_SHF(440)),*(float*)(d+DW2_SHF(68)));}}}
#else
void disp_shadows(void){float pos[4];int i;Model*p;sceVif1PkRef(gVif1Packet+DW2_FRAME_PARITY*32,gDispShadowHead,4,0,0,0);p=gDData;for(i=0;i<28;i++,p++){if(p->active){u8*d=p->data;if(!*(int*)(d+56)){pos[0]=*(float*)(d+336);pos[1]=*(float*)(d+392);pos[2]=*(float*)(d+344);DispShadow(pos,(u8*)p+64,*(float*)(d+440),*(float*)(d+68));}}}for(i=0;i<28;i++,p++){if(p->active){u8*d=p->data;pos[0]=*(float*)(d+336);pos[1]=*(float*)(d+392);pos[2]=*(float*)(d+344);DispShadow2(pos,(u8*)p+64,*(float*)(d+440),*(float*)(d+68));}}}
#endif
