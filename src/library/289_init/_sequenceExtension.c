#include "289_init.h"

static u_char *_buffbase = (u_char *)0x70000000;
static u_long _sprtagdata[64] __attribute__((aligned(64)));
static u_long128 _bstag[129] __attribute__((aligned(64)));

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
