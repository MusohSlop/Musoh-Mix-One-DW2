#include "254_videodec.h"

int mpegNodata(sceMpeg *mp, void *cbdata, void *anyData)
{
    proceedAudio();
    kpmSwitchThread();
    kpmViBufAddDMA(&pPlayMovWork->videoDec.vibuf);
    return 1;
}
