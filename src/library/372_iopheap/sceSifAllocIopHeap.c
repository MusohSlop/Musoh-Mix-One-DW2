#include "372_iopheap.h"

void *sceSifAllocIopHeap(unsigned int size)
{
    if (_bind < 0)
        return 0;
    _aih_data = size;
    if (sceSifCallRpc(&cd, 1, 0, &_aih_data, 4, &rdata, 4, 0, 0) < 0)
        return 0;
    return (void *)rdata;
}
