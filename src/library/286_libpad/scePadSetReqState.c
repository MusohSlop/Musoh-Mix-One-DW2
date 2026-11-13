#include "286_libpad.h"

int scePadSetReqState(int port, int slot, int state)
{
    struct PadArea *p = PAD_AREA(port, slot);

    sceSifWriteBackDCache(p, 256);
    PAD_CUR(p)->reqState = state;
    return 1;
}
