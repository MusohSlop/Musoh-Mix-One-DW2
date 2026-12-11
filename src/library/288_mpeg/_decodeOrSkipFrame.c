#include "288_mpeg.h"

int _decodeOrSkipFrame(sceMpeg *mp, int count, int mode)
{
    _sceMpegSys *sys = mp->sys;
    int skipped = 0;
    int ret;

    if (mode == -1 || count < mode) {
        if (!sys->isStarted) {
            mp->frameCount = 0;
            sys->isStarted = 1;
        }
        ret = _updateRefImage(0);
        ret = ret && _decPicture(_totalFrames, sys->nDecoded);
    } else {
        skipped = 1;
        ret = _updateRefImage(0);
        _dispatchMpegCbNodata(mp);
    }
    _outputFrame(_totalFrames, sys->nDecoded);
    if (_picture_structure != 3 && !skipped)
        _isSecondField = !_isSecondField;
    mp->frameCount = _totalFrames - sys->iac;
    if (!_isSecondField) {
        _totalFrames++;
        sys->nDecoded++;
    }
    return ret;
}
