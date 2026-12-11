#include "365_intr.h"
#include "ee_macros.h"

int iDisableIntc(int ch)
{
    int ret = _iDisableIntc(ch);
    EE_SYNC();
    return ret;
}
