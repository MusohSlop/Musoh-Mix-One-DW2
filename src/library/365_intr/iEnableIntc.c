#include "365_intr.h"
#include "ee_macros.h"

int iEnableIntc(int ch)
{
    int ret = _iEnableIntc(ch);
    EE_SYNC();
    return ret;
}
