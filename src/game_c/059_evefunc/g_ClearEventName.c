#include "059_evefunc.h"
/* KPuts* return their plcon id; returning it keeps the plain jal (this cc1 only sibcalls void-valued calls) */

int KPutsFade(int id, int mode, int frames);

int g_ClearEventName(int fade)
{
    if (_sMotEveData.plcon_on[1]) {
        if (fade) {
            return KPutsFade(_sMotEveData.plcon_id[1], 1, fade);
        } else {
            return KPutsPlconClear(_sMotEveData.plcon_id[1]);
        }
    }
}
