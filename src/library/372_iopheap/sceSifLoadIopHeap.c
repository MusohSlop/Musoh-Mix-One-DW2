#include "372_iopheap.h"

int sceSifLoadIopHeap(const char *path, void *addr)
{
    int i;

    if (_bind < 0)
        return 0;
    for (i = 0; i < 252 && (_lih_data.name[i] = path[i]) != 0; i++)
        ;
    if (i == 252) {
        i = 251;
        _lih_data.name[251] = 0;
    }
    _lih_data.addr = (unsigned int)addr;
    _lih_data.name[251] = 0;
    if (sceSifCallRpc(&cd, 3, 0, &_lih_data, i + 5, &rdata, 4, 0, 0) < 0)
        return -1;
    return rdata;
}
