#include "372_iopheap.h"

int sceSifFreeIopHeap(void *addr)
{
    if (_bind < 0)
        return 0;
    _fih_data = (unsigned int)addr;
    if (sceSifCallRpc(&cd, 2, 0, &_fih_data, 4, &rdata, 4, 0, 0) < 0)
        return -1;
    return rdata;
}
