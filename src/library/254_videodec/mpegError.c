#include "254_videodec.h"

int mpegError(sceMpeg *mp, void *cbdata, void *anyData)
{
    kpmVideoDecAbort(&pPlayMovWork->videoDec);
    *(int *)((char *)pPlayMovWork + 0x344748) = -1;
    return 1;
}
