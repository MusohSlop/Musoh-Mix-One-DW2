#include "291_mpc.h"

void _dispRefImageField(_RefImage *top, _RefImage *bot, int n)
{
    _sceMpegSys *sys = _theSceMpeg->sys;
    _RefImage *first, *second;
    int fl = 0;

    if (_picture_structure == 2) {
        first = top;
        second = bot;
        fl = 0x40;
    } else {
        first = bot;
        second = top;
    }
    _getPtsDtsFlags(first, &_theSceMpeg->pts, &_theSceMpeg->dts, &_theSceMpeg->flags);
    sys->i80 = _theSceMpeg->pts;
    sys->l88 = 1;
    _getPtsDtsFlags(second, &_theSceMpeg->pts2nd, &_theSceMpeg->dts2nd, &_theSceMpeg->flags2nd);
    sys->i80 = _theSceMpeg->pts2nd;
    sys->l88 = 1;
    sys->dispWidth = first->dispWidth;
    _theSceMpeg->flags |= fl;
    _theSceMpeg->flags2nd |= fl;
    sys->dispHeight = first->dispHeight;
    sys->centerOff[0] = first->disp[0];
    sys->centerOff[1] = second->disp[1];
    sys->ic0 = first->disp[3];
    sys->ic4 = second->disp[4];
    if (_isOutSizeOK(top) && top->isValid == 1 && bot->isValid == 1) {
        top->mbh *= 2;
        if (sys->ib0)
            _csc_storeRefImage(top);
        else
            _cpr8(top);
        top->mbh >>= 1;
        _markOutput();
    }
}
