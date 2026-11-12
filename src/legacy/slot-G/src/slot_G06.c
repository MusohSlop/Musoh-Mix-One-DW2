typedef unsigned long long u64;
struct Tex113{int fields[8];};
struct Clut113{u64 words[4];};
extern struct Tex113 EInfBanTexInfo[2];
extern int EInf_BanMan[4];
extern unsigned char EInf_BanPkt[2][432];
extern struct Clut113 *gulClutData;
extern u64 sprt_tex0;
extern void GSPRM_InitVif1Code(void*,int),GSPRM_InitSprtPacket(void*,u64,struct Tex113*,int);
void EINF_InitBan(void){
 int i,j;unsigned char*p;struct Tex113*t;
 EInf_BanMan[0]=0;EInf_BanMan[3]=0;
 for(i=0;i<2;i++){
  unsigned char *pkt=EInf_BanPkt[i];GSPRM_InitVif1Code(pkt,26);p=pkt+16;
  for(j=0;j<2;j++){
   t=&EInfBanTexInfo[j];GSPRM_InitSprtPacket(p,(sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[t->fields[6]+80].words[0]>>6)<<37),t,65535);
   *(u64*)(p+48)=0x8000000044ULL;p+=208;
  }
 }
}
