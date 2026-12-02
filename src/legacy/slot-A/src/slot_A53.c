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
typedef unsigned long long u64;
extern u8 GOver_Pkt[],TitleBgPkt[],TitleStartPkt[],TitleFadePkt[],gVif1Packet[];
extern int TitleBgColor,TitleStartDisp,TitleStartAlpha,TitleFadeColor,TitleFadeAlpha;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void GOVER_Draw(int color){int buffer=DW2_FRAME_PARITY;u8 *p=GOver_Pkt+buffer*224;*(u64*)(p+176)=(u64)color|((u64)color<<8)|((u64)color<<16)|0x100000000ULL;*(u64*)(p+176)|=0x80000000ULL;d2_open(p,14);d2s_sprite(p+16);d2_close(gVif1Packet+buffer*32);}
#else
void GOVER_Draw(int color){int buffer=DW2_FRAME_PARITY;u8 *p=GOver_Pkt+buffer*224;*(u64*)(p+176)=(u64)color|((u64)color<<8)|((u64)color<<16)|0x100000000ULL;*(u64*)(p+176)|=0x80000000ULL;sceVif1PkRef(gVif1Packet+buffer*32,p,14,0,0,0);}
#endif
