#include "291_mpc.h"

int _slice0(int frame, int MBAmax)
{
    int PMV[2][2][2];
    int motion_vertical_field_select[2][2];
    int dmvector[2];
    int MBA, MBAinc, macroblock_type, motion_type, dct_type;
    int ret;

    MBA = 0;
    MBAinc = 0;
    if ((ret = _sliceA0(MBAmax, &MBA, &MBAinc, PMV)) != 0)
        return ret;
    _isError = 0;
next:
    if (MBA >= MBAmax)
        return 0;
    _mbcont.e[_mbcont.cur].isSkipped = 0;
    if (!_waitBdecOut())
        return 2;
    if (MBAinc == 0) {
        if (!_peepBit(23) || _isError) {
            _isError = 0;
            return 3;
        }
        MBAinc = _mbAddressIncrement();
        if (_isError)
            goto resync;
    }
    if (MBA >= MBAmax) {
        _Error("Too many macroblocks in picture");
        return 2;
    }
    if (MBAinc == 1) {
        if (!_decMB0(&macroblock_type, &motion_type, &dct_type, PMV, motion_vertical_field_select, dmvector)) {
resync:
            _isError = 0;
            return 1;
        }
    } else {
        if (!_skipMB0(PMV, &motion_type, motion_vertical_field_select[0], &macroblock_type))
            goto fail;
    }
    if (!_motionComp0(MBA, MBAinc, macroblock_type, motion_type, PMV, motion_vertical_field_select, dmvector)) {
fail:
        _isError = 0;
        return 2;
    }
    if (MBA)
        _doMC(_mbcont.cur ^ 1);
    MBA++;
    _mbcont.cur ^= 1;
    MBAinc--;
    goto next;
}
