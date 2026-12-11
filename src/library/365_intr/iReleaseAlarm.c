#include "365_intr.h"
#include "ee_macros.h"

int iReleaseAlarm(int id)
{
    int ret = _iReleaseAlarm(id);
    EE_SYNC();
    return ret;
}
