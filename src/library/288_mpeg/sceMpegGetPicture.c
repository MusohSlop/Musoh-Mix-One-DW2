#include "288_mpeg.h"

int sceMpegGetPicture(sceMpeg *mp, u_long128 *imgdata, int mbcount)
{
    _sceMpegSys *sys = mp->sys;
    sys->ib0 = 1;
    sys->imageBuff = (u_long128 *)(((u_int)imgdata & 0x0fffffff) | 0x20000000);
    sys->ie4 = mbcount;
    sys->ie0 = 0;
    sys->idc = 0;
    return _getpic(mp);
}
