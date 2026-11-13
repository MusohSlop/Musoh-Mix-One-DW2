#include "286_libpad.h"

int scePadRead(int port, int slot, unsigned char *rdata)
{
    struct PadArea *p = PAD_AREA(port, slot);
    struct PadArea *q;

    sceSifWriteBackDCache(p, 256);
    q = PAD_CUR(p);
    memcpy(rdata, q->data, q->length);
    return q->length;
}
