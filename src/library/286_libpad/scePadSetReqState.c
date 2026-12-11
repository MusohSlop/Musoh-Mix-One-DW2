#include "286_libpad.h"

int scePadSetReqState(int port, int slot, int state)
{
    struct PadArea *p = PAD_AREA(port, slot);
    int i;

    sceSifWriteBackDCache(p, 256);
    i = p[0].frame < p[1].frame;
    PAD_FRAME(p, i)->reqState = state;
    return 1;
}
