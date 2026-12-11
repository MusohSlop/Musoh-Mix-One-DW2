#include "286_libpad.h"

int scePadSetButtonInfo(int port, int slot, int info)
{
    buffer[3] = info;
    buffer[0] = 0x80000109;
    buffer[1] = port;
    buffer[2] = slot;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadSetButtonInfo: rpc error\n");
        return 0;
    }
    if (buffer[4] == 1)
        scePadSetReqState(port, slot, 2);
    return buffer[4];
}
