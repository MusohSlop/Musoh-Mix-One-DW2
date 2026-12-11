#include "286_libpad.h"

int scePadGetPortMax(void)
{
    buffer[0] = 0x8000010b;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadSetButtonInfo: rpc error\n");
        return 0;
    }
    return buffer[3];
}
