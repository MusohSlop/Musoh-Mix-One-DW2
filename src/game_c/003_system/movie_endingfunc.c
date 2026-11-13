#include "003_system.h"

typedef struct Vif1Packet { void *base; void *current; u32 rest[6]; } Vif1Packet;
extern Vif1Packet gVif1Packet[2];
extern int gVU1DmaChan;
extern int sceGsSyncPath(int mode, unsigned short timeout);
extern void sceGsResetPath(void);
extern void sceVif1PkReset(Vif1Packet *), sceVif1PkEnd(Vif1Packet *, int), sceVif1PkTerminate(Vif1Packet *);
extern void ending_funccall(int buffer, int arg);
extern void FlushCache(int);
extern void sceDmaSend(int channel, void *tag);

void movie_endingfunc(int arg)
{
    if (sceGsSyncPath(0, 0) < 0)
        sceGsResetPath();
    sceVif1PkReset(&gVif1Packet[*(int *)0x70003ffc]);
    ending_funccall(*(int *)0x70003ffc, arg);
    sceVif1PkEnd(&gVif1Packet[*(int *)0x70003ffc], 0);
    sceVif1PkTerminate(&gVif1Packet[*(int *)0x70003ffc]);
    FlushCache(0);
    sceDmaSend(gVU1DmaChan, gVif1Packet[*(int *)0x70003ffc].current);
    if (sceGsSyncPath(0, 0) < 0)
        sceGsResetPath();
    *(int *)0x70003ffc ^= 1;
}
