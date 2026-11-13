#include "286_libpad.h"

int scePadGetReqState(int port, int slot)
{
    struct PadArea *p = PAD_AREA(port, slot);

    sceSifWriteBackDCache(p, 256);
    return PAD_CUR(p)->reqState;
}
