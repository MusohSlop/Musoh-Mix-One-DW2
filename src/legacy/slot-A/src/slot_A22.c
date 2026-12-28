#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_setprim_rec.h"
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
void TITLE_StartDraw(void)
{
    int buffer;
    u8 *packet;

    if (!TitleStartDisp) return;

    /* Keep the complete localized Start sprite and its pulse on every device. */
    buffer = DW2_FRAME_PARITY;
    packet = TitleStartPkt + buffer * 224;
    *(u64 *)(packet + 176) = ((u64)TitleStartAlpha << 24) | 0x100808080ULL;
    d2_open(packet, 14);
    d2s_sprite(packet + 16);
    d2_close(gVif1Packet + buffer * 32);
}
#else
void TITLE_StartDraw(void){if(TitleStartDisp){int buffer=DW2_FRAME_PARITY;u8 *p=TitleStartPkt+buffer*224;*(u64*)(p+176)=((u64)TitleStartAlpha<<24)|0x100808080ULL;sceVif1PkRef(gVif1Packet+buffer*32,p,14,0,0,0);}}
#endif
extern u8 maindata[];
extern int TDspMode;
extern unsigned int TDspTime;
