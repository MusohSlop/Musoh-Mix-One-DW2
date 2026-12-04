#include "frame_parity.h"
#include "003_system.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_draw2d.h"
#endif

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the packet as d2_packet_init (port/src/draw2d.c) and sceGifPacket have it: where it is written up
   to, where it begins, its open tag, its GIF tag (four pointers; 16 bytes in 32-bit as on the PS2) */
typedef struct GifPacket { u32 *current; void *base; void *tag; void *giftag; } GifPacket;
#else
typedef struct GifPacket { u32 word[4]; } GifPacket;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a frame packet keeps 32 bytes (gVif1Packet[2], whose other views are 32-byte arrays); the port uses
   its first three pointers (port/src/draw2d.c d2_packet_init) */
typedef struct Vif1Packet { void *base; void *current; u32 rest[__SIZEOF_POINTER__ == 8 ? 4 : 6]; } Vif1Packet;
#else
typedef struct Vif1Packet { void *base; void *current; u32 rest[6]; } Vif1Packet;
#endif
extern GifPacket gPacket[2];
extern Vif1Packet gVif1Packet[2];
extern int giIntcHandlerID;
extern int sceGsSyncV(int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int r_vsync(void), r_display_field(void);
#endif
extern void DisableIntc(int), EnableIntc(int), FlushCache(int);
extern void sceGifPkInit(GifPacket *, void *), sceVif1PkInit(Vif1Packet *, void *);
extern int AddIntcHandler(int, int (*)(int), int);
extern int main_callback(int);

void set_main_callback(void)
{
    int field;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_vsync();                          /* PC: the renderer's display (port/src/display.c, platform.c) */
    r_vsync();
#else
    sceGsSyncV(0);
    sceGsSyncV(0);
#endif
    DisableIntc(2);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* the frame's packets (port/src/draw2d.c), in port memory at their PS2 offsets (named_memory.c) */
        extern void *dw2_packet_buffer(unsigned int ps2);
        d2_packet_init(&gPacket[0], dw2_packet_buffer(0x100000), 1);
        d2_packet_init(&gPacket[1], dw2_packet_buffer(0x110000), 1);
        d2_packet_init(&gVif1Packet[0], dw2_packet_buffer(0x120000), 0);
        d2_packet_init(&gVif1Packet[1], dw2_packet_buffer(0x190000), 0);
    }
#else
    sceGifPkInit(&gPacket[0], (void *)0x100000);
    sceGifPkInit(&gPacket[1], (void *)0x110000);
    sceVif1PkInit(&gVif1Packet[0], (void *)0x120000);
    sceVif1PkInit(&gVif1Packet[1], (void *)0x190000);
#endif
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    {   /* PC: timer 1 counts from 0 (port/src/platform.c); timer 0 is never read */
        extern void dw2_timer_start(void);
        dw2_timer_start();
    }
#else
    *(volatile int *)0x10000800 = 0;
    *(volatile int *)0x10000010 = 0x83;
    *(volatile int *)0x10000810 = 0x83;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    field = r_vsync();
#else
    field = sceGsSyncV(0);
#endif
    gbMainRun = 0;
    gbDrawFlag = 1;
    giFrameCnt = 0;
    DW2_FRAME_PARITY = !field;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    giVSyncCnt = r_display_field();
#else
    giVSyncCnt = (*(volatile u64 *)0x12001000 >> 13) & 1;
#endif
    giIntcHandlerID = AddIntcHandler(2, main_callback, 0);
    EnableIntc(2);
}
