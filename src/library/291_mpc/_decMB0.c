#include "291_mpc.h"

extern void _motionVectors(int PMV[2][2][2], int dmvector[2], int motion_vertical_field_select[2][2], int s,
                           int motion_vector_count, int mv_format, int h_r_size, int v_r_size, int dmv,
                           int mvscale);

int _decMB0(int *macroblock_type, int *motion_type, int *dct_type, int PMV[2][2][2],
            int motion_vertical_field_select[2][2], int dmvector[2])
{
    int motion_vector_count, mv_format, dmv, mvscale;
    _MbContEntry *e;

    *IPU_CTRL = (*IPU_CTRL & ~0x07000000) | (_picture_coding_type << 24);
    *macroblock_type = _ipuVdec(1);
    if (*macroblock_type == 0) {
        _Error("Invalid macroblock_type code: 0");
        _isError = 1;
        return 0;
    }
    if (*macroblock_type & 0xc) {
        if (_picture_structure == 3 && _frame_pred_frame_dct)
            *motion_type = 2;
        else
            *motion_type = _nextBit(2);
    } else if ((*macroblock_type & 1) && _concealment_motion_vectors) {
        *motion_type = (_picture_structure == 3) ? 2 : 1;
    }
    if (_picture_structure == 3) {
        motion_vector_count = (*motion_type == 1) ? 2 : 1;
        mv_format = (*motion_type == 2);
    } else {
        motion_vector_count = (*motion_type == 2) ? 2 : 1;
        mv_format = 0;
    }
    dmv = (*motion_type == 3);
    mvscale = (mv_format == 0 && _picture_structure == 3);
    *dct_type = (_picture_structure == 3 && !_frame_pred_frame_dct && (*macroblock_type & 3)) ? _nextBit(1) : 0;
    if (*macroblock_type & 0x10)
        _qscqsc = _nextBit(5);
    if ((*macroblock_type & 8) || ((*macroblock_type & 1) && _concealment_motion_vectors)) {
        if (_isMpeg2)
            _motionVectors(PMV, dmvector, motion_vertical_field_select, 0, motion_vector_count, mv_format,
                           _f_code[0][0] - 1, _f_code[0][1] - 1, dmv, mvscale);
        else
            _motionVector(PMV[0][0], dmvector, _forward_f_code - 1, _forward_f_code - 1, 0, 0,
                          _full_pel_forward_vector);
    }
    if (_isError)
        return 0;
    if (*macroblock_type & 4) {
        if (_isMpeg2)
            _motionVectors(PMV, dmvector, motion_vertical_field_select, 1, motion_vector_count, mv_format,
                           _f_code[1][0] - 1, _f_code[1][1] - 1, 0, mvscale);
        else
            _motionVector(PMV[0][1], dmvector, _backward_f_code - 1, _backward_f_code - 1, 0, 0,
                          _full_pel_backward_vector);
    }
    if (_isError)
        return 0;
    if ((*macroblock_type & 1) && _concealment_motion_vectors)
        _flushBuf(1);
    if (*macroblock_type & 3) {
        e = &_mbcont.e[_mbcont.cur];
        *D3_MADR = ((u_int)e->dct & 0x0fffffff) | 0x80000000;
        *D3_QWC = 48;
        *D3_CHCR = 0x100;
        _waitIpuIdle();
        _sendIpuCommand(0x20000000 | ((*macroblock_type & 1) << 27) | (_sp_dcr << 26) | (*dct_type << 25) | (_qscqsc << 16));
    } else {
        _mbcont.e[_mbcont.cur].isSkipped = 1;
    }
    _sp_dcr = 0;
    if (_isError)
        return 0;
    if (!(*macroblock_type & 1))
        _sp_dcr = 1;
    if ((*macroblock_type & 1) && !_concealment_motion_vectors) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    }
    if (_picture_coding_type == 2 && !(*macroblock_type & 9)) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (_picture_structure == 3) {
            *motion_type = 2;
        } else {
            *motion_type = 1;
            motion_vertical_field_select[0][0] = (_picture_structure == 2);
        }
    }
    return 1;
}
