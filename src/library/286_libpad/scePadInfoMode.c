#include "286_libpad.h"

int scePadInfoMode(int port, int slot, int term, int offs)
{
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = term;
    buffer[4] = offs;
    buffer[0] = 0x80000104;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadInfoMode: rpc error\n");
        return 0;
    }
    return buffer[5];
}
