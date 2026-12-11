#include "291_mpc.h"

int _decPicture(int frame, int n)
{
    _RefImage *ref;
    int ret;

    if (_picture_structure == 3 && _isSecondField) {
        _Error("odd number of field pictures");
        _isSecondField = 0;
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
    default:
        ref = _curFrame;
        _Error("unknown picture sutructure");
        break;
    }
    ret = _pictureData0(frame);
    if (ret)
        ref->isValid = 1;
    return ret;
}
