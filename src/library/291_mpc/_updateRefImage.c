#include "291_mpc.h"

extern long _headerPts, _headerDts;
extern int _frame_center_horizontal_offset[3];
extern int _frame_center_vertical_offset[3];

int _updateRefImage(int flag)
{
    _sceMpegSys *sys = _theSceMpeg->sys;
    _RefImage *ref = 0;
    _RefImage *tmp;
    int lim = (_picture_structure == 3) ? 2 : 4;
    int ret = 0;

    if (_picture_coding_type == 3) {
        _curFrame = _zFrame;
        _curTop = _zTop;
        _curBot = _zBot;
        if (sys->countI + sys->countP >= lim) {
            sys->brokenLink = 0;
            _broken_link = 0;
            _closed_gop = 0;
        }
        if ((sys->brokenLink || _broken_link) && !_closed_gop) {
            _forwFrame->isValid = 0;
            _forwTop->isValid = 0;
            _forwBot->isValid = 0;
        }
        sys->brokenLink = 0;
        _broken_link = 0;
        if (_picture_structure == 3) {
            if (_forwFrame->isValid == 1 || _closed_gop)
                if (_backFrame->isValid == 1)
                    ret = 1;
        } else {
            if ((_forwTop->isValid == 1 && _forwBot->isValid == 1) || _closed_gop)
                if (_backTop->isValid == 1 && _backBot->isValid == 1)
                    ret = 1;
        }
    } else {
        if (!flag) {
            tmp = _forwFrame;
            _forwFrame = _backFrame;
            _backFrame = tmp;
            tmp = _forwTop;
            _forwTop = _backTop;
            _backTop = tmp;
            tmp = _forwBot;
            _forwBot = _backBot;
            _backBot = tmp;
        }
        _curFrame = _backFrame;
        _curTop = _backTop;
        _curBot = _backBot;
        if (_picture_structure == 3) {
            if (_picture_coding_type != 2 || _forwFrame->isValid == 1)
                ret = 1;
        } else {
            _RefImage *field = (_picture_structure == 1) ? _backBot : _backTop;
            if (_picture_coding_type != 2 || (flag && field->isValid == 1)
                || (_forwTop->isValid == 1 && _forwBot->isValid == 1))
                ret = 1;
        }
    }
    switch (_picture_structure) {
    case 3:
        ref = _curFrame;
        break;
    case 1:
        ref = _curTop;
        break;
    case 2:
        ref = _curBot;
        break;
    }
    ref->isValid = 0;
    ref->pts = _headerPts;
    ref->dts = _headerDts;
    ref->flag[0] = _picture_coding_type;
    ref->flag[1] = _picture_structure;
    ref->flag[2] = _progressive_sequence;
    ref->flag[3] = _progressive_frame;
    ref->flag[4] = _top_field_first;
    ref->flag[5] = _repeat_first_field;
    ref->disp[0] = _frame_center_horizontal_offset[0];
    ref->disp[1] = _frame_center_horizontal_offset[1];
    ref->disp[2] = _frame_center_horizontal_offset[2];
    ref->disp[3] = _frame_center_vertical_offset[0];
    ref->disp[4] = _frame_center_vertical_offset[1];
    ref->disp[5] = _frame_center_vertical_offset[2];
    ref->dispWidth = _display_horizontal_size;
    ref->dispHeight = _display_vertical_size;
    return ret;
}
