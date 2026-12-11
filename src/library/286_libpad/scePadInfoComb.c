#include "286_libpad.h"

int scePadInfoComb(int port, int slot, int term, int offs)
{
    buffer[1] = port;
    buffer[2] = slot;
    buffer[3] = term;
    buffer[4] = offs;
    buffer[0] = 0x80000103;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadInfoComb: rpc error\n");
        return -1;
    }
    return buffer[5];
}
