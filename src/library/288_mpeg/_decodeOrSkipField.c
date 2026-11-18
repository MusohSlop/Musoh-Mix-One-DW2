#include "288_mpeg.h"

int _decodeOrSkipField(sceMpeg *mp, int count, int mode)
{
    _sceMpegSys *sys = mp->sys;
    int doDecode = 0;
    int ret;
    int st;

    _isSecondField = 0;
    if (mode == -1 || count < mode)
        doDecode = 1;
    if (!sys->isStarted) {
        mp->frameCount = 0;
        sys->isStarted = 1;
    }
    if (_updateRefImage(0) && doDecode)
        _decPicture(_totalFrames, sys->nDecoded);
    _isSecondField = 1;
    if (!_nextHeader()) {
        _sceMpegFlush(mp);
        sys->isEnd = 1;
        return 0;
    }
    st = (sys->structure == 1) ? 2 : 1;
    if (_picture_structure != st)
        return -1;
    ret = _updateRefImage(1);
    if (doDecode)
        ret = ret && _decPicture(_totalFrames, sys->nDecoded);
    else
        ret = 0;
    _outputFrame(_totalFrames, sys->nDecoded);
    _isSecondField = 0;
    mp->frameCount = _totalFrames - sys->iac;
    _totalFrames++;
    sys->nDecoded++;
    if (!doDecode)
        _dispatchMpegCbNodata(mp);
    return ret;
}
