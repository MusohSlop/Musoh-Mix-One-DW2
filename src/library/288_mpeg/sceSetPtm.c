#include "288_mpeg.h"

void sceSetPtm(sceMpeg *mp, long ptm)
{
    _sceMpegSys *sys = mp->sys;
    sys->ptm = ptm;
    sys->isPtm = 1;
}
