#include "291_mpc.h"

void _motionVector(int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv, int mvscale,
                   int full_pel_vector)
{
    int motion_code, motion_residual;

    motion_code = _ipuVdec(2);
    motion_residual = (h_r_size != 0 && motion_code != 0) ? _nextBit(h_r_size) : 0;
    decode_motion_vector(&PMV[0], h_r_size, motion_code, motion_residual, full_pel_vector);
    if (dmv)
        dmvector[0] = _dmVector();
    motion_code = _ipuVdec(2);
    motion_residual = (v_r_size != 0 && motion_code != 0) ? _nextBit(v_r_size) : 0;
    if (mvscale)
        PMV[1] >>= 1;
    decode_motion_vector(&PMV[1], v_r_size, motion_code, motion_residual, full_pel_vector);
    if (mvscale)
        PMV[1] <<= 1;
    if (dmv)
        dmvector[1] = _dmVector();
}
