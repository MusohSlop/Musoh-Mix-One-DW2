typedef unsigned long long u64;
struct Tex{int fields[8];};struct Clut{u64 words[4];};
extern struct Tex GdMrTexInfo;extern char GdMrGageXYPos[32];extern char GdMrGageColor[2][64];extern int GdMrGageLen;extern char GdMrPkt[2][672];extern struct Clut*gulClutData;extern u64 sprt_tex0;
extern void GSPRM_InitVif1Code(void*,int),GSPRM_InitGourPacket(void*,void*,int,void*),GSPRM_InitSprtPacket(void*,u64,struct Tex*,int);
void GDISP_InitMorale(void){int i,j;GdMrGageLen=0;for(i=0;i<2;i++){char*packet=GdMrPkt[i];GSPRM_InitVif1Code(packet,41);for(j=0;j<2;j++){GSPRM_InitGourPacket(packet+224+j*224,GdMrGageXYPos,65534,GdMrGageColor[j]);}GSPRM_InitSprtPacket(packet+16,(sprt_tex0&0xfff8001fffffffffULL)|((gulClutData[GdMrTexInfo.fields[6]+80].words[0]>>6)<<37),&GdMrTexInfo,65535);}}
