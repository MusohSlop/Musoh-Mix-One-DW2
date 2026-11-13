#include "372_iopheap.h"

int sceSifInitIopHeap(void)
{
    int i;

    while (1) {
        if (sceSifBindRpc(&cd, 0x80000003, 0) < 0)
            return -1;
        if (cd.serve != 0)
            break;
        i = 0x100000;
        while (i--)
            ;
    }
    _bind = 0;
    return 0;
}
