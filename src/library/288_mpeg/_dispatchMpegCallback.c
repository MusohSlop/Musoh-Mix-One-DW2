#include "288_mpeg.h"

int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata)
{
    _sceMpegSys *sys;
    sceMpegCallback func;
    int ret = 0;

    if (mp && (sys = mp->sys)) {
        func = sys->cb[cbdata->type].func;
        if (func)
            ret = func(mp, cbdata, sys->cb[cbdata->type].data);
    }
    return ret;
}
