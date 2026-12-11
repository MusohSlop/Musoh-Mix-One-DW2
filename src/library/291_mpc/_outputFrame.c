#include "291_mpc.h"

void _outputFrame(int frame, int n)
{
    _sceMpegSys *sys = _theSceMpeg->sys;

    if (n) {
        if (_picture_structure == 3) {
            if (_picture_coding_type == 3)
                _dispRefImage(_zFrame, frame - 1);
            else
                _dispRefImage(_forwFrame, frame - 1);
        } else {
            _RefImage *top, *bot;
            if (_picture_coding_type == 3) {
                top = _zTop;
                bot = _zBot;
            } else {
                top = _forwTop;
                bot = _forwBot;
            }
            _dispRefImageField(top, bot, frame - 1);
        }
    }
    if (sys->isPtm == 1)
        sys->isPtm = 2;
}
