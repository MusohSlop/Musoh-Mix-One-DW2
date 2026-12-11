#include "288_mpeg.h"

void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb)
{
    _sceMpegSys *sys = mp->sys;
    *ni = sys->decodeModeI;
    *np = sys->decodeModeP;
    *nb = sys->decodeModeB;
}
