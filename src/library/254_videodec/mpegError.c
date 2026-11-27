#include "254_videodec.h"

int mpegError(sceMpeg *mp, void *cbdata, void *anyData)
{
    kpmVideoDecAbort(&pPlayMovWork->videoDec);
    pPlayMovWork->error = -1;
    return 1;
}
