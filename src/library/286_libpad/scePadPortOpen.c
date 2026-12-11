#include "286_libpad.h"

int scePadPortOpen(int port, int slot, void *addr)
{
    struct PadArea *p;
    int i;

    if ((unsigned int)addr & 0xf) {
        printf("PadPortOpen: addr is not 16 byte align.\n");
        return 0;
    }
    p = addr;
    for (i = 0; i < 2; i++, p++) {
        p->frame = 0;
        p->state = 2;
        p->ok = 0;
        memset(p->data, 0xff, 32);
        p->length = 0;
    }
    buffer[0] = 0x80000100;
    buffer[1] = port;
    buffer[2] = slot;
    buffer[4] = (unsigned int)addr;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadPortOpen: rpc error\n");
        return 0;
    }
    PadData[port][slot].open = 1;
    PadData[port][slot].addr = addr;
    return buffer[3];
}
