#include "254_videodec.h"

int mpegRestartDMA(sceMpeg *mp, void *cbdata, void *anyData)
{
    kpmViBufRestartDMA(&pPlayMovWork->videoDec.vibuf);
    return 1;
}
