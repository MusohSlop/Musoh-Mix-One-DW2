#include "365_intr.h"
#include "ee_macros.h"

int iSetAlarm(u_short time, void (*callback)(int, u_short, void *), void *arg)
{
    int ret = _iSetAlarm(time, callback, arg);
    EE_SYNC();
    return ret;
}
