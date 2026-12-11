#include "288_mpeg.h"

void sceMpegSetDefaultPtsGap(sceMpeg *mp, long pts)
{
    _sceMpegSys *sys = mp->sys;
    sys->isPtsGap = 1;
    sys->ptsGap = pts;
}
