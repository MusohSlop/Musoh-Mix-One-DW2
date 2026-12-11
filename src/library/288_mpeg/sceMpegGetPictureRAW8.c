#include "288_mpeg.h"

int sceMpegGetPictureRAW8(sceMpeg *mp, u_long128 *imgdata, int mbcount)
{
    _sceMpegSys *sys = mp->sys;
    sys->ie4 = mbcount;
    sys->imageBuff = (u_long128 *)(((u_int)imgdata & 0x0fffffff) | 0x20000000);
    sys->ib0 = 0;
    sys->ie0 = 0;
    sys->idc = 0;
    return _getpic(mp);
}
