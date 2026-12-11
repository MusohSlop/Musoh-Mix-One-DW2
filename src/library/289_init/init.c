#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

void _initSeqAgain(void)
{
    _isMpeg2 = 0;
    _ipuSetMPEG1(1);
}

void _lastFrame(int n)
{
    if (_isSecondField)
        _Error("the second field is missing");
    else if (_picture_structure == 3)
        _dispRefImage(_backFrame, n - 1);
    else
        _dispRefImageField(_backTop, _backBot, n - 1);
    _isSecondField = 0;
}

void _clearOnce(void)
{
    _ipuSetMPEG1(1);
    _mbcont.e[0].buf = _buffbase;
    _mbcont.e[0].dct = (u_long128 *)(_buffbase + 6144);
    _mbcont.e[1].buf = _buffbase + 6912;
    _mbcont.e[1].dct = (u_long128 *)(_buffbase + 13056);
    _mbcont.cur = 0;
}

void _clearEach(void)
{
    _isTop32dirty = 1;
    _sp_dcr = 0;
    *D3_CHCR = 0;
    *D4_CHCR = 0;
    *D8_CHCR = 0;
    *D3_QWC = 0;
    *D4_QWC = 0;
    *D8_QWC = 0;
    *IPU_CTRL = 0x40000000;
    sceIpuSync(0, 0);
}

void _ErrMessage(char *msg)
{
    printf("[MPEG ERROR]%s\n", msg);
}

void _Error1(const char *fmt, int arg)
{
    char buf[256];

    sprintf(buf, fmt, arg);
    _Error(buf);
}

void _Error(char *msg)
{
    sceMpegCbDataError cbdata;

    if (_theSceMpeg && _theSceMpeg->sys && _theSceMpeg->sys->cb[0].func) {
        cbdata.type = 0;
        cbdata.errMessage = msg;
        _dispatchMpegCallback(_theSceMpeg, (sceMpegCbData *)&cbdata);
    } else {
        _ErrMessage(msg);
    }
}

int _sendDataToIPU(u_long128 *p, int size)
{
    u_long *tag = (u_long *)UNCACHED(_bstag);
    int n;

    while (size > 0) {
        n = (size > 0xfff40) ? 0xfff40 : size;
        size -= n;
        *tag = ((u_long)((u_int)p & 0x0fffffff) << 32) | ((u_long)(size ? 3 : 0) << 28) | (u_int)((n + 15) / 16);
        p = (u_long128 *)((u_char *)p + n);
        tag += 2;
    }
    *D4_TADR = (u_int)_bstag & 0x0fffffff;
    *D4_QWC = 0;
    *D4_CHCR = 0x105;
}

int _RefImageInit(_RefImage *ref, int width, int height)
{
    ref->width = width;
    ref->height = height;
    ref->mbw = width >> 4;
    ref->mbh = height >> 4;
    return 1;
}

void _sequenceHeader(void)
{
    u_int v;

    _theSceMpeg->sys->structure = 0;
    v = _nextBit(32);
    _frame_rate_code = v & 0xf;
    _aspect_ratio_information = (v >> 4) & 0xf;
    _horizontal_size = v >> 20;
    _vertical_size = (v >> 8) & 0xfff;
    if (_vertical_size > 2800)
        _Error("vertical size > 2800");
    v = _nextBit(30);
    _constrained_parameters_flag = v & 1;
    _vbv_buffer_size_value = (v >> 1) & 0x3ff;
    _bit_rate_value = v >> 12;
    if ((_load_intra_quantizer_matrix = _nextBit(1)) != 0) {
        _waitIpuIdle();
        _sendIpuCommand(0x50000000);
        _waitIpuIdle();
    } else {
        _setDefaultQM(0x50000000, defIQM);
    }
    if ((_load_non_intra_quantizer_matrix = _nextBit(1)) != 0) {
        _waitIpuIdle();
        _sendIpuCommand(0x58000000);
        _waitIpuIdle();
    } else {
        _setDefaultQM(0x58000000, defNIQM);
    }
    _extensionAndUserData();
    _initSeq(_theSceMpeg);
}

void _initSeq(sceMpeg *mp)
{
    _sceMpegSys *sys = mp->sys;
    int h;
    u_int size;

    if (!_isMpeg2) {
        _progressive_frame = 1;
        _chroma_format = 1;
        _progressive_sequence = 1;
        _matrix_coefficients = 5;
        _frame_pred_frame_dct = 1;
        _picture_structure = 3;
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
    mp->height = _picHeight;
    mp->width = _picWidth;
    _cWidth = _picWidth >> 1;
    _cHeight = _picHeight >> 1;
    size = (u_int)((_picHeight * 384) * _picWidth) >> 8;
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

void _initRefImages(_RefImage *f0, _RefImage *f1, _RefImage *f2, _RefImage *t0, _RefImage *t1,
                    _RefImage *t2, _RefImage *b0, _RefImage *b1, _RefImage *b2,
                    u_char *buf0, u_char *buf1, u_char *buf2)
{
    int sz = _picWidth * _picHeight / 512 * 384;

    f0->buf = (u_long128 *)UNCACHED(buf0);
    f1->buf = (u_long128 *)UNCACHED(buf1);
    f2->buf = (u_long128 *)UNCACHED(buf2);
    t0->buf = (u_long128 *)UNCACHED(buf0);
    t1->buf = (u_long128 *)UNCACHED(buf1);
    t2->buf = (u_long128 *)UNCACHED(buf2);
    b0->buf = (u_long128 *)UNCACHED(buf0 + sz);
    b1->buf = (u_long128 *)UNCACHED(buf1 + sz);
    b2->buf = (u_long128 *)UNCACHED(buf2 + sz);
}

void _setDefaultQM(u_int cmd, u_long128 *qm)
{
    sceMpegCbData cbdata;

    cbdata.type = 2;
    _dispatchMpegCallback(_theSceMpeg, &cbdata);
    _waitIpuIdle();
    *IPU_CMD = 0;
    _waitIpuIdle();
    *D4_MADR = (u_int)qm & 0x0fffffff;
    *D4_QWC = 4;
    *D4_CHCR = 0x101;
    _sendIpuCommand(cmd);
    _waitIpuIdle();
    cbdata.type = 3;
    _dispatchMpegCallback(_theSceMpeg, &cbdata);
}

void _sequenceExtension(void)
{
    u_int v;
    int bre, hse, vse, vbe;

    _isMpeg2 = 1;
    _ipuSetMPEG1(0);
    v = _nextBit(28);
    bre = (v >> 1) & 0xfff;
    _chroma_format = (v >> 17) & 3;
    vse = (v >> 13) & 3;
    hse = (v >> 15) & 3;
    if (_chroma_format != 1)
        _Error("_chroma_format needs to be 1: 420");
    _profile_and_level_indication = v >> 20;
    _progressive_sequence = (v >> 19) & 1;
    v = _nextBit(16);
    _frame_rate_extension_d = v & 0x1f;
    _frame_rate_extension_n = (v >> 5) & 3;
    _low_delay = (v >> 7) & 1;
    vbe = v >> 8;
    if (_profile_and_level_indication != 72 && _profile_and_level_indication != 88)
        _Error("Unsupported profile/level");
    _horizontal_size = (hse << 12) | (_horizontal_size & 0xfff);
    _vertical_size = (vse << 12) | (_vertical_size & 0xfff);
    _bit_rate_value += bre << 18;
    _vbv_buffer_size_value += vbe << 10;
}

void _sequenceDisplayExtension(void)
{
    _video_format = _nextBit(3);
    if ((_color_description = _nextBit(1)) != 0) {
        _color_primaries = _nextBit(8);
        _transfer_characteristics = _nextBit(8);
        _matrix_coefficients = _nextBit(8);
    }
    _display_horizontal_size = _nextBit(14);
    _nextBit(1);
    _display_vertical_size = _nextBit(14);
}

void _sequenceScalableExtension(void)
{
    _Error("_sequenceScalableExtension() is not implemented");
}

void _unknown_extension(void)
{
    _Error("Unknown Extension");
}

void _pictureSpatialScalableExtension(void)
{
    _Error("_pictureSpatialScalableExtension is not supported");
}

void _pictureTemporalScalableExtension(void)
{
    _Error("_pictureTemporalScalableExtension is not supported");
}
