#include "059_evefunc.h"

void free(void *);

void g_CloseEventStageData(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (_sMotEveData.stage_data[i]) {
            free(_sMotEveData.stage_data[i]);
            _sMotEveData.stage_data[i] = 0;
        }
        if (_sMotEveData.stage_file[i]) {
            free(_sMotEveData.stage_file[i]);
            _sMotEveData.stage_file[i] = 0;
        }
    }
    for (i = 6; i < 12; i++) {
        if (_sMotEveData.stage_data[i]) {
            free(_sMotEveData.stage_data[i]);
            _sMotEveData.stage_data[i] = 0;
        }
        if (_sMotEveData.stage_file[i]) {
            free(_sMotEveData.stage_file[i]);
            _sMotEveData.stage_file[i] = 0;
        }
    }
}
