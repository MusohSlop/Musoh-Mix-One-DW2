#include "291_mpc.h"

extern int sprintf(char *buf, const char *fmt, ...);

int _isOutSizeOK(_RefImage *ref)
{
    _sceMpegSys *sys = _theSceMpeg->sys;
    char buf[256];
    int ok;

    if (sys->ie0)
        ok = sys->idc >= ref->width && sys->ie0 >= ref->height;
    else
        ok = sys->ie4 >= ref->mbw * ref->mbh;
    if (!ok) {
        sprintf(buf, "Too small buffer size for %dx%d picture\n", ref->width, ref->height);
        _Error(buf);
    }
    return ok;
}

