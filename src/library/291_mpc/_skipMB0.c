#include "291_mpc.h"

int _skipMB0(int PMV[2][2][2], int *motion_type, int motion_vertical_field_select[2], int *macroblock_type)
{
    int ret = 1;

    _sp_dcr = 1;
    _mbcont.e[_mbcont.cur].isSkipped = 1;
    if (_picture_coding_type == 2)
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
    if (_picture_structure == 3) {
        *motion_type = 2;
    } else {
        *motion_type = 1;
        motion_vertical_field_select[0] = motion_vertical_field_select[1] = (_picture_structure == 2);
    }
    if (_picture_coding_type == 1) {
        _Error("skiped macroblock in I picure is not allowed");
        ret = 0;
    }
    *macroblock_type &= ~1;
    return ret;
}
