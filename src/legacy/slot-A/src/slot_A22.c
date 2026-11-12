typedef unsigned char u8;
typedef unsigned long long u64;
extern u8 GOver_Pkt[],TitleBgPkt[],TitleStartPkt[],TitleFadePkt[],gVif1Packet[];
extern int TitleBgColor,TitleStartDisp,TitleStartAlpha,TitleFadeColor,TitleFadeAlpha;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
void TITLE_StartDraw(void){if(TitleStartDisp){int buffer=*(int*)0x70003ffc;u8 *p=TitleStartPkt+buffer*224;*(u64*)(p+176)=((u64)TitleStartAlpha<<24)|0x100808080ULL;sceVif1PkRef(gVif1Packet+buffer*32,p,14,0,0,0);}}
extern u8 maindata[];
extern int TDspMode;
extern unsigned int TDspTime;
