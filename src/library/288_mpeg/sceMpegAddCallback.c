#include "288_mpeg.h"

sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback func, void *anyData)
{
    _sceMpegSys *sys = mp->sys;
    sceMpegCallback old;
    sys->cb[type].data = anyData;
    old = sys->cb[type].func;
    sys->cb[type].func = func;
    return old;
}
