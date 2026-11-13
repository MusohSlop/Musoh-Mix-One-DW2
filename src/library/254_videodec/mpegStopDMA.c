#include "254_videodec.h"

int mpegStopDMA(sceMpeg *mp, void *cbdata, void *anyData)
{
    kpmViBufStopDMA(&pPlayMovWork->videoDec.vibuf);
    return 1;
}
