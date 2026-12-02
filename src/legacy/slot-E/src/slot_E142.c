#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_draw2d.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
extern void (*NowLoadDispFunc)(void);
extern unsigned int gNLcnt;
extern char gPacket[2][16],gVif1Packet[2][32];
extern int fade_proc(void*,int);
extern void sceGifPkEnd(void*,int,int,int),sceGifPkTerminate(void*),sceVif1PkEnd(void*,int),sceVif1PkTerminate(void*),iFlushCache(int),SetSwap(int);
void NowLoading(void) {
    NowLoadDispFunc();
    if(gNLcnt<16) {fade_proc(gVif1Packet[DW2_FRAME_PARITY],DW2_FRAME_PARITY);gNLcnt++;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2_packet_end(gPacket[DW2_FRAME_PARITY]);
    d2_packet_end(gVif1Packet[DW2_FRAME_PARITY]);
#else
    sceGifPkEnd(gPacket[DW2_FRAME_PARITY],0,0,0);
    sceGifPkTerminate(gPacket[DW2_FRAME_PARITY]);
    sceVif1PkEnd(gVif1Packet[DW2_FRAME_PARITY],0);
    sceVif1PkTerminate(gVif1Packet[DW2_FRAME_PARITY]);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    iFlushCache(0);
#endif
    SetSwap(1);
}
