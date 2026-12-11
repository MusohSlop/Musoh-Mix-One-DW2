#include "288_mpeg.h"

int sceMpegGetPictureRAW8xy(sceMpeg *mp, u_long128 *imgdata, int mbw, int mbh)
{
    _sceMpegSys *sys = mp->sys;
    sys->ie0 = mbh << 4;
    sys->imageBuff = (u_long128 *)(((u_int)imgdata & 0x0fffffff) | 0x20000000);
    sys->ie4 = mbw * mbh;
    sys->idc = mbw << 4;
    sys->ib0 = 0;
    return _getpic(mp);
}
