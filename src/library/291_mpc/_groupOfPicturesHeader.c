#include "291_mpc.h"

void _groupOfPicturesHeader(void)
{
    _theSceMpeg->sys->brokenLink = 0;
    _tmpRefBase = _trFrameNumberA + 1;
    _tmpRefGOPreset = 1;
    _drop_frame_flag = _nextBit(1);
    _time_code_hours = _nextBit(5);
    _time_code_minutes = _nextBit(6);
    _nextBit(1);
    _time_code_seconds = _nextBit(6);
    _time_code_pictures = _nextBit(6);
    _closed_gop = _nextBit(1);
    _broken_link = _nextBit(1);
    _extensionAndUserData();
}
