#include "288_mpeg.h"

int _decodeOrSkip(sceMpeg *mp, int count, int mode)
{
    if (_picture_structure != 3)
        return _decodeOrSkipField(mp, count, mode);
    else
        return _decodeOrSkipFrame(mp, count, mode);
}
