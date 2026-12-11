#include "286_libpad.h"

int scePadEnd(void)
{
    buffer[0] = 0x8000010e;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadClose: rpc error\n");
        return 0;
    }
    if (buffer[3] == 1)
        isInit = 0;
    return buffer[3];
}
