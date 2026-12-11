#include "288_mpeg.h"

int _dispatchMpegCbNodata(sceMpeg *mp)
{
    sceMpegCbData cbdata;
    cbdata.type = 1;
    return _dispatchMpegCallback(mp, &cbdata);
}
