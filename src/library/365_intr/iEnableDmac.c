#include "365_intr.h"
#include "ee_macros.h"

int iEnableDmac(int ch)
{
    int ret = _iEnableDmac(ch);
    EE_SYNC();
    return ret;
}
