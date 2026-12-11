#include "288_mpeg.h"

int sceSetBrokenLink(sceMpeg *mp, int flag)
{
    _sceMpegSys *sys = mp->sys;
    int old = sys->brokenLink;
    sys->brokenLink = flag;
    return old;
}
