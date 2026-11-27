#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define SMES_STG_Y 0
#define SMES_STG_H 512
#else
#define SMES_STG_Y -8
#define SMES_STG_H 448
#endif
typedef unsigned long long u64;struct Tex{int fields[8];};
extern struct Tex SMesStgTexInfo[2];extern int SMES_StgTime;extern u64 SMES_Tex0[8];extern char SMStgPkt[2][608];
extern void change_gulbufdata(int),SMES_ReadStageData(void),GSPRM_InitVif1Code(void*,int),GSPRM_InitTilePacket(void*,int*,int,int*,int*),GSPRM_InitSprtPacket(void*,u64,struct Tex*,int);
void SMES_InitStage(void){int i,j,xy[4],size[4],color[4];char*p;change_gulbufdata(1);SMES_ReadStageData();SMES_StgTime=0;xy[0]=0;xy[1]=SMES_STG_Y;size[0]=640;size[1]=SMES_STG_H;color[0]=color[1]=color[2]=0;color[3]=128;for(i=0;i<2;i++){char*packet=SMStgPkt[i];GSPRM_InitVif1Code(packet,37);p=packet+192;GSPRM_InitTilePacket(packet+16,xy,65535,size,color);for(j=0;j<2;j++){GSPRM_InitSprtPacket(p,SMES_Tex0[6+j],&SMesStgTexInfo[j],65535);*(u64*)(p+48)=0x8000000048ULL;p+=208;}}}
