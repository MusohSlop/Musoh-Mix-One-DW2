#include "286_libpad.h"

int scePadPortClose(int port, int slot)
{
    buffer[1] = port;
    buffer[2] = slot;
    buffer[0] = 0x8000010d;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadPortClose: rpc error\n");
        return 0;
    }
    return buffer[3];
}
