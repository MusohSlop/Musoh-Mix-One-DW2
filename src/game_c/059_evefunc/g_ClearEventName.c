#include "059_evefunc.h"

void KPutsFade(int id, int mode, int frames);

void g_ClearEventName(int fade)
{
    if (_sMotEveData.plcon_on[1]) {
        if (fade) {
            KPutsFade(_sMotEveData.plcon_id[1], 1, fade);
        } else {
            KPutsPlconClear(_sMotEveData.plcon_id[1]);
        }
    }
}
