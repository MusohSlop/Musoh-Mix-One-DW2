#include "288_mpeg.h"

void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb)
{
    _sceMpegSys *sys = mp->sys;
    sys->decodeModeI = ni;
    sys->decodeModeP = np;
    sys->decodeModeB = nb;
}
