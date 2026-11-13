#include "250_playmov.h"

int CheckAbort(void)
{
    int ret;

    if (pPlayMovWork->abortFunc == 0)
        return 0;
    ret = pPlayMovWork->abortFunc();
    if (ret > 0) {
        kpmVideoDecAbort(&pPlayMovWork->videoDec);
        return ret;
    }
    return 0;
}
