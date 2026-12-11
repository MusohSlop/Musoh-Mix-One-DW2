#include "365_intr.h"
#include "ee_macros.h"

int SetAlarm(u_short time, void (*func)(int, u_short, void *), void *arg)
{
    int eie, ret;

    EE_MFC0_STATUS(eie);
    eie &= 0x10000;
    if (eie)
        EE_DI();
    ret = _SetAlarm(time, func, arg);
    EE_SYNC();
    if (eie)
        EE_EI();
    return ret;
}
