#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

void _initSeq(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    int h;
    u_int size;

    if (!_isMpeg2) {
        _progressive_sequence = 1;
        _chroma_format = 1;
        _progressive_frame = 1;
        _picture_structure = 3;
        _frame_pred_frame_dct = 1;
        _matrix_coefficients = 5;
    }
    _widthMB = (_horizontal_size + 15) >> 4;
    if (_isMpeg2 && !_progressive_sequence)
        h = ((_vertical_size + 31) >> 5) << 1;
    else
        h = (_vertical_size + 15) >> 4;
    _heightMB = h;
    _picWidth = _widthMB << 4;
    _picHeight = h << 4;
    if (_picWidth == mp->width && _picHeight == mp->height)
        return;
    mp->width = _picWidth;
    mp->height = _picHeight;
    _cWidth = _picWidth >> 1;
    _cHeight = _picHeight >> 1;
    size = (u_int)((_picWidth * 384) * _picHeight) >> 8;
    _alalcFree(&sys->alalc);
    sys->refBuf[0] = _alalcAlloc(&sys->alalc, size, 64);
    sys->refBuf[1] = _alalcAlloc(&sys->alalc, size, 64);
    sys->refBuf[2] = _alalcAlloc(&sys->alalc, size, 64);
    _initRefImages(&_refFrame0, &_refFrame1, &_refFrame2, &_refTop0, &_refTop1, &_refTop2,
                   &_refBot0, &_refBot1, &_refBot2, sys->refBuf[0], sys->refBuf[1], sys->refBuf[2]);
    _RefImageInit(&_refFrame0, _picWidth, _picHeight);
    _RefImageInit(&_refFrame1, _picWidth, _picHeight);
    _RefImageInit(&_refFrame2, _picWidth, _picHeight);
    _RefImageInit(&_refTop0, _picWidth, _picHeight / 2);
    _RefImageInit(&_refTop1, _picWidth, _picHeight / 2);
    _RefImageInit(&_refTop2, _picWidth, _picHeight / 2);
    _RefImageInit(&_refBot0, _picWidth, _picHeight / 2);
    _RefImageInit(&_refBot1, _picWidth, _picHeight / 2);
    _RefImageInit(&_refBot2, _picWidth, _picHeight / 2);
}
