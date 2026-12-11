#include "286_libpad.h"

int scePadGetState(int port, int slot)
{
    struct PadArea *p = PAD_AREA(port, slot);
    int i;

    sceSifWriteBackDCache(p, 256);
    i = p[0].frame < p[1].frame;
    if (PAD_FRAME(p, i)->state == 6 && scePadGetReqState(port, slot) == 2)
        return 5;
    return PAD_FRAME(p, i)->state;
}
