#include "288_mpeg.h"

int sceMpegReset(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    sys->isEnd = 0;
    sys->nDecoded = 0;
    sys->isStarted = 0;
    mp->frameCount = 0;
    sys->i80 = -1;
    sys->iac = 0;
    _clearEach();
    _totalFrames = 0;
    _initSeqAgain();
}
