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
extern u8 TitleBgPkt[],TitleFadePkt[],gVif1Packet[];
extern int TitleBgColor,TitleFadeColor,TitleFadeAlpha;
extern void sceVif1PkRef(void *,void *,int,int,int,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void TITLE_BgDraw(void){int color=TitleBgColor;int buffer=DW2_FRAME_PARITY;u8*p=TitleBgPkt+buffer*224;*(u64*)(p+176)=(u64)color|((u64)color<<8)|((u64)color<<16)|0x100000000ULL;*(u64*)(p+176)|=0x80000000ULL;d2_open(p,14);d2s_sprite(p+16);d2_close(gVif1Packet+buffer*32);}
void TITLE_FadeDraw(void){if(TitleFadeAlpha>0){int color=TitleFadeColor;u64 alpha=TitleFadeAlpha;int buffer=DW2_FRAME_PARITY;u8*p=TitleFadePkt+buffer*192;*(u64*)(p+168)=(u64)color|((u64)color<<8)|((u64)color<<16)|0x100000000ULL;*(u64*)(p+168)|=(u64)alpha<<24;d2_open(p,12);d2s_tile(p+16);d2_close(gVif1Packet+buffer*32);}}
#else
void TITLE_BgDraw(void){int color=TitleBgColor;int buffer=DW2_FRAME_PARITY;u8*p=TitleBgPkt+buffer*224;*(u64*)(p+176)=(u64)color|((u64)color<<8)|((u64)color<<16)|0x100000000ULL;*(u64*)(p+176)|=0x80000000ULL;sceVif1PkRef(gVif1Packet+buffer*32,p,14,0,0,0);}
void TITLE_FadeDraw(void){if(TitleFadeAlpha>0){int color=TitleFadeColor;u64 alpha=TitleFadeAlpha;int buffer=DW2_FRAME_PARITY;u8*p=TitleFadePkt+buffer*192;*(u64*)(p+168)=(u64)color|((u64)color<<8)|((u64)color<<16)|0x100000000ULL;*(u64*)(p+168)|=(u64)alpha<<24;sceVif1PkRef(gVif1Packet+buffer*32,p,12,0,0,0);}}
#endif
