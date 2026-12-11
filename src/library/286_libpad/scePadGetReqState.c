#include "286_libpad.h"

int scePadGetReqState(int port, int slot)
{
    struct PadArea *p = PAD_AREA(port, slot);
    int i;

    sceSifWriteBackDCache(p, 256);
    i = p[0].frame < p[1].frame;
    return PAD_FRAME(p, i)->reqState;
}
