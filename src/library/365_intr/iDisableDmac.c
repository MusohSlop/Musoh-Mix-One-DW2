#include "365_intr.h"
#include "ee_macros.h"

int iDisableDmac(int ch)
{
    int ret = _iDisableDmac(ch);
    EE_SYNC();
    return ret;
}
