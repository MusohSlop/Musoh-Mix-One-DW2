#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): an info is 48 bytes on x86-64 (IMES_DrawInfo's ImesInfo: the owner pointer, the position 16-aligned) */
typedef unsigned long long u64;struct Tex{int fields[8];};struct Clut{u64 words[4];};struct Info{int state;char pad[__SIZEOF_POINTER__ == 8 ? 44 : 28];};
#else
typedef unsigned long long u64;struct Tex{int fields[8];};struct Clut{u64 words[4];};struct Info{int state;char pad[28];};
#endif
extern struct Info IMES_InfoMan[3];extern int IMES_InfoCash;extern char IMES_InfoPkt[2][3][848];extern struct Clut*gulClutData;
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
/* EU: the item-message sprites use the kanji texture word KanjiTex0 (set by the EU KPutsTexPalInit) */
extern u64 KanjiTex0;
#define IMES_TEX0 KanjiTex0
#else
extern u64 sprt_tex0;
#define IMES_TEX0 sprt_tex0
#endif
extern void GSPRM_InitVif1Code(void*,int),GSPRM_InitSprtPacket(void*,u64,struct Tex*,int);
void IMES_InitInfo(void){int i,j,k;char*p;struct Tex t;IMES_InfoCash=0;for(i=2;i>=0;i--)IMES_InfoMan[i].state=0;t.fields[0]=t.fields[1]=0;t.fields[2]=t.fields[3]=0;t.fields[4]=t.fields[5]=0;t.fields[7]=1;for(i=0;i<2;i++){for(j=0;j<3;j++){char*packet=IMES_InfoPkt[i][j];GSPRM_InitVif1Code(packet,52);p=packet+16;for(k=0;k<4;k++){int clut=k<=1?5:6;GSPRM_InitSprtPacket(p,(IMES_TEX0&0xfff8001fffffffffULL)|((gulClutData[clut+80].words[0]>>6)<<37),&t,65535);*(u64*)(p+48)=0x8000000044ULL;p+=208;}}}}
