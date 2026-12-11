#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

void _sequenceHeader(void)
{
    u_int v;

    _theSceMpeg->sys->structure = 0;
    v = _nextBit(32);
    _frame_rate_code = v & 0xf;
    _aspect_ratio_information = (v >> 4) & 0xf;
    _vertical_size = (v >> 8) & 0xfff;
    _horizontal_size = v >> 20;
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
