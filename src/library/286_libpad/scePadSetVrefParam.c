#include "286_libpad.h"

typedef struct { unsigned char b[12]; } PadVref12;

int scePadSetVrefParam(int port, int slot, const unsigned char *data)
{
    buffer[0] = 0x8000010a;
    buffer[1] = port;
    buffer[2] = slot;
    *(PadVref12 *)&buffer[3] = *(const PadVref12 *)data;
    if (sceSifCallRpc(&padsif[0], 1, 0, buffer, 128, buffer, 128, 0, 0) < 0) {
        kprintf("PadSetButtonInfo: rpc error\n"); /* sic: the original reuses this message */
        return 0;
    }
    if (buffer[7] == 1)
        scePadSetReqState(port, slot, 2);
    return buffer[7];
}
