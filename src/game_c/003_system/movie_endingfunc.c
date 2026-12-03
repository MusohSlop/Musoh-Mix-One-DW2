#include "frame_parity.h"
#include "003_system.h"

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a frame packet keeps 32 bytes (gVif1Packet[2], whose other views are 32-byte arrays); the port uses
   its first three pointers (port/src/draw2d.c d2_packet_init) */
typedef struct Vif1Packet { void *base; void *current; u32 rest[__SIZEOF_POINTER__ == 8 ? 4 : 6]; } Vif1Packet;
#else
typedef struct Vif1Packet { void *base; void *current; u32 rest[6]; } Vif1Packet;
#endif
extern Vif1Packet gVif1Packet[2];
extern int gVU1DmaChan;
extern int sceGsSyncPath(int mode, unsigned short timeout);
extern void sceGsResetPath(void);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern int r_sync(int mode);
#include "dw2_draw2d.h"
#endif
extern void sceVif1PkReset(Vif1Packet *), sceVif1PkEnd(Vif1Packet *, int), sceVif1PkTerminate(Vif1Packet *);
extern void ending_funccall(int buffer, int arg);
extern void FlushCache(int);
extern void sceDmaSend(int channel, void *tag);

void movie_endingfunc(int arg)
{
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);                          /* PC: the renderer's wait for the drawing (never fails) */
#else
    if (sceGsSyncPath(0, 0) < 0)
        sceGsResetPath();
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    d2_packet_reset(&gVif1Packet[DW2_FRAME_PARITY], 0);
    ending_funccall(DW2_FRAME_PARITY, arg);
    r_send(0, gVif1Packet[DW2_FRAME_PARITY].current);
#else
    sceVif1PkReset(&gVif1Packet[DW2_FRAME_PARITY]);
    ending_funccall(DW2_FRAME_PARITY, arg);
    sceVif1PkEnd(&gVif1Packet[DW2_FRAME_PARITY], 0);
    sceVif1PkTerminate(&gVif1Packet[DW2_FRAME_PARITY]);
    FlushCache(0);
    sceDmaSend(gVU1DmaChan, gVif1Packet[DW2_FRAME_PARITY].current);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    r_sync(0);
#else
    if (sceGsSyncPath(0, 0) < 0)
        sceGsResetPath();
#endif
    DW2_FRAME_PARITY ^= 1;
}
