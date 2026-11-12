typedef unsigned char u8;
typedef unsigned long long u64;
extern u8 GOver_Pkt[],TitleBgPkt[],TitleStartPkt[],TitleFadePkt[],gVif1Packet[];
extern int TitleBgColor,TitleStartDisp,TitleStartAlpha,TitleFadeColor,TitleFadeAlpha;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
void GOVER_Draw(int color){int buffer=*(int*)0x70003ffc;u8 *p=GOver_Pkt+buffer*224;*(u64*)(p+176)=(u64)color|((u64)color<<8)|((u64)color<<16)|0x100000000ULL;*(u64*)(p+176)|=0x80000000ULL;sceVif1PkRef(gVif1Packet+buffer*32,p,14,0,0,0);}
