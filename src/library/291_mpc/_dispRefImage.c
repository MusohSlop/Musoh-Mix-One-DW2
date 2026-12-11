#include "291_mpc.h"

void _dispRefImage(_RefImage *ref, int n)
{
    _sceMpegSys *sys = _theSceMpeg->sys;

    _getPtsDtsFlags(ref, &_theSceMpeg->pts, &_theSceMpeg->dts, &_theSceMpeg->flags);
    sys->i80 = _theSceMpeg->pts;
    sys->l88 = _showCount[(int)(_theSceMpeg->flags >> 5) & 0xf];
    sys->dispWidth = ref->dispWidth;
    sys->dispHeight = ref->dispHeight;
    sys->centerOff[0] = ref->disp[0];
    sys->centerOff[1] = ref->disp[1];
    sys->ibc = ref->disp[2];
    sys->ic0 = ref->disp[3];
    sys->ic4 = ref->disp[4];
    sys->ic8 = ref->disp[5];
    if (_isOutSizeOK(ref) && ref->isValid == 1) {
        if (sys->ib0)
            _csc_storeRefImage(ref);
        else
            _cpr8(ref);
        _markOutput();
    }
}
