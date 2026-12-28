#include "072_mainknj.h"
extern unsigned char MKNJ_NamePkt[2][28 * MKNJ_PLATE_SIZE];
extern MknjTexInfo MKNJ_HPTexInfo[4];
extern int MKNJ_NameDisp;
extern u64 sprt_tex0;
extern void GSPRM_InitVif1Code(void*,int);
extern void GSPRM_InitSprtPacket(void*,u64,MknjTexInfo*,int);
#if DW2_REGION >= DW2_REGION_US
extern void GSPRM_InitGourTexPacket_EXT(void *packet, u64 tex0, MknjTexInfo *info, int z, MknjColor *color);
#endif
void MKNJ_InitName(void)
{
 int frame=0,name,i;
 unsigned char *packet,*sprite,*text;
 MknjTexInfo *info;
 /* US: the texture mask is taken once for the plate and the HP sprites. */
#if DW2_REGION >= DW2_REGION_US
 u64 mask=0xfff8001fffffffffULL;
#define MKNJ_TEX0_MASK mask
#else
#define MKNJ_TEX0_MASK 0xfff8001fffffffffULL
#endif
 u64 prim=((u64)128<<32)|68;
 MKNJ_NameDisp=0;
 do {
  name=0;packet=MKNJ_NamePkt[frame];
  do {
   GSPRM_InitVif1Code(packet,MKNJ_PLATE_QWC);
   text=packet+16;
#if DW2_REGION >= DW2_REGION_US
   GSPRM_InitGourTexPacket_EXT(text,(sprt_tex0&MKNJ_TEX0_MASK)|((gulClutData[0xa20/8]>>6)<<37),&MKNJ_NameTexInfo,65535,MKNJ_NameColor);
#else
   GSPRM_InitGourTexPacket(text,SCE_GS_SET_TEX0(gulTexData[8]>>6,16,20,10,10,1,0,gulClutData[0x24e0/8]>>6,2,0,0,4),&MKNJ_NameTexInfo,65535,MKNJ_NameColor);
#endif
   *(u64*)(text+48)=prim;
   for(i=0;i<4;i++) {
    MknjTexInfo *current;
    u64 clut;
    info=&MKNJ_HPTexInfo[i];
    current=info;
    sprite=packet+MKNJ_PLATE_HP+i*208;
    clut=*(u64*)((char*)gulClutData+info->pad[0]*32+0xa00);
    GSPRM_InitSprtPacket(sprite,(sprt_tex0&MKNJ_TEX0_MASK)|((clut>>6)<<37),current,65535);
    *(u64*)(sprite+48)=prim;
   }
   name++;packet+=MKNJ_PLATE_SIZE;
  }while(name<28);
  frame++;
 }while(frame<2);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 {extern void dw2_mknj_plates_fill(void);dw2_mknj_plates_fill();}   /* PC: the plates of a battle with more units (MKNJ_DrawName.c) */
#endif
}
