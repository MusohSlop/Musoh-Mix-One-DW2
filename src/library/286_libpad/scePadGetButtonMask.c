#include "286_libpad.h"

int scePadGetButtonMask(int port, int slot)
{
    buffer[1] = port;
    buffer[2] = slot;
    buffer[0] = 0x80000108;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadGetButtonMask: rpc error\n");
        return 0;
    }
    return buffer[3];
}
