#include "288_mpeg.h"

void sceMpegResetDefaultPtsGap(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    sys->isPtsGap = 0;
    sys->ptsGap = 0;
}
