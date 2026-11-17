#include "072_mainknj.h"
extern unsigned char MKNJ_NamePkt[2][0x78c0];
extern MknjTexInfo MKNJ_HPTexInfo[4];
extern int MKNJ_NameDisp;
extern u64 sprt_tex0;
extern void GSPRM_InitVif1Code(void*,int);
extern void GSPRM_InitSprtPacket(void*,u64,MknjTexInfo*,int);
void MKNJ_InitName(void)
{
 int frame=0,name,i;
 unsigned char *packet,*sprite,*text;
 MknjTexInfo *info;
 u64 prim=((u64)128<<32)|68;
 MKNJ_NameDisp=0;
 do {
  name=0;packet=MKNJ_NamePkt[frame];
  do {
   GSPRM_InitVif1Code(packet,68);
   text=packet+16;sprite=packet+272;
   GSPRM_InitGourTexPacket(text,SCE_GS_SET_TEX0(gulTexData[8]>>6,16,20,10,10,1,0,gulClutData[0x24e0/8]>>6,2,0,0,4),&MKNJ_NameTexInfo,65535,MKNJ_NameColor);
   info=MKNJ_HPTexInfo;
   *(u64*)(text+48)=prim;
   i=3;
   do {
    MknjTexInfo *current=info;
    u64 clut=*(u64*)((char*)gulClutData+info->pad[0]*32+0xa00);
    info++;i--;
    GSPRM_InitSprtPacket(sprite,(sprt_tex0&0xfff8001fffffffffULL)|((clut>>6)<<37),current,65535);
    *(u64*)(sprite+48)=prim;
    sprite+=208;
   }while(i>=0);
   name++;packet+=1104;
  }while(name<28);
  frame++;
 }while(frame<2);
}
