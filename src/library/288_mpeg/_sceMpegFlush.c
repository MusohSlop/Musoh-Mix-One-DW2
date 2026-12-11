#include "288_mpeg.h"

int _sceMpegFlush(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    int ret = 0;

    if (sys->nDecoded && sys->isStarted) {
        _lastFrame(_totalFrames);
        ret = 1;
        mp->frameCount = _totalFrames - sys->iac;
        sys->nDecoded = 0;
    }
    return ret;
}
