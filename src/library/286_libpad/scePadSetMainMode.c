#include "286_libpad.h"

int scePadSetMainMode(int port, int slot, int offs, int lock)
{
    buffer[3] = offs;
    buffer[4] = lock;
    buffer[0] = 0x80000105;
    buffer[1] = port;
    buffer[2] = slot;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadSetMainMode: rpc error\n");
        return 0;
    }
    if (buffer[5] == 1)
        scePadSetReqState(port, slot, 2);
    return buffer[5];
}
