#include "291_mpc.h"

void _markOutput(void)
{
    _sceMpegSys *sys = _theSceMpeg->sys;

    if (sys->isStarted != 2) {
        sys->isStarted = 2;
        sys->iac = _totalFrames;
    }
    _isOutputPicture = 1;
}
