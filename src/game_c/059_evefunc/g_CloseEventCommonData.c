#include "059_evefunc.h"

void free(void *);

void g_CloseEventCommonData(void)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (_sMotEveData.common_data[i]) {
            free(_sMotEveData.common_data[i]);
            _sMotEveData.common_data[i] = 0;
        }
    }
    for (i = 0; i < 23; i++) {
        if (_sMotEveData.common_file[i]) {
            free(_sMotEveData.common_file[i]);
            _sMotEveData.common_file[i] = 0;
        }
    }
    if (_sMotEveData.common_work) {
        free(_sMotEveData.common_work);
        _sMotEveData.common_work = 0;
    }
}
