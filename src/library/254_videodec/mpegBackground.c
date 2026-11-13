#include "254_videodec.h"

int mpegBackground(sceMpeg *mp, void *cbdata, void *anyData)
{
    proceedAudio();
    return 1;
}
