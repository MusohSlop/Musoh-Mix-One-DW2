#include "291_mpc.h"

extern int _sliceB(void);
extern int _mbAddressIncrement(void);

int _sliceA0(int frame, int *MBA, int *MBAinc, int PMV[2][2][2])
{
    u_int code;
    int slice_vert_pos_ext;

    _isError = 0;
    _nextStartCode();
    code = _peepBit(32);
    if (code < 0x101 || code > 0x1af) {
        _Error1("slice_start_code(0x%08x) out of range", code);
        return 2;
    }
    _flushBuf(32);
    slice_vert_pos_ext = _sliceB();
    *MBAinc = _mbAddressIncrement();
    if (_isError) {
        _Error("_sliceA0(): error happens");
        return 1;
    }
    *MBA = ((slice_vert_pos_ext << 7) + (code & 255) - 1) * _widthMB + *MBAinc - 1;
    *MBAinc = 1;
    _sp_dcr = 1;
    PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
    PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    return 0;
}
