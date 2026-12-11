#include "365_intr.h"
#include "ee_macros.h"

int ReleaseAlarm(int id)
{
    int eie, ret;

    EE_MFC0_STATUS(eie);
    eie &= 0x10000;
    if (eie)
        EE_DI();
    ret = _ReleaseAlarm(id);
    EE_SYNC();
    if (eie)
        EE_EI();
    return ret;
}
