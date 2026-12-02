#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "frame_parity.h"
#include "dw2_draw2d.h"
#else
#define DW2_FRAME_PARITY_ADDR 0x70003ffc
#define DW2_FRAME_PARITY (*(int *)DW2_FRAME_PARITY_ADDR)
#endif
extern char gPacket[32],gVif1Packet[64];
extern volatile int gbMainRun;
extern void flush_dprint(void*),sceGifPkEnd(void*,int,int,int),sceGifPkTerminate(void*),sceVif1PkEnd(void*,int),sceVif1PkTerminate(void*),FlushCache(int),ResetActuator(void),SectorReadListCallback(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
int wait_vsync(void){volatile int*active=(volatile int*)DW2_FRAME_PARITY_ADDR;flush_dprint(gPacket+*active*16);d2_packet_end(gPacket+*active*16);d2_packet_end(gVif1Packet+*active*32);FlushCache(0);gbMainRun=0;
#else
int wait_vsync(void){volatile int*active=(volatile int*)DW2_FRAME_PARITY_ADDR;flush_dprint(gPacket+*active*16);sceGifPkEnd(gPacket+*active*16,0,0,0);sceGifPkTerminate(gPacket+*active*16);sceVif1PkEnd(gVif1Packet+*active*32,0);sceVif1PkTerminate(gVif1Packet+*active*32);FlushCache(0);gbMainRun=0;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
 /* PC: the wait for the vertical-blank handler gives the processor away meanwhile (port/src/platform.c) */
 {extern void dw2_pc_idle(void);while(!gbMainRun){dw2_pc_idle();}}
#else
 while(!gbMainRun){}
#endif
 ResetActuator();SectorReadListCallback();return *active;}
