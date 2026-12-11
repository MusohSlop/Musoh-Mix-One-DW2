#include "286_libpad.h"

int scePadGetSlotMax(int port)
{
    buffer[1] = port;
    buffer[0] = 0x8000010c;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadSetButtonInfo: rpc error\n");
        return 0;
    }
    return buffer[3];
}
