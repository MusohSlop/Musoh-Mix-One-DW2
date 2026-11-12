#include "ee_macros.h"

void RotMatrixYZX(float *angles, float matrix[4][4])
{
    float work[4][4] __attribute__((aligned(16)));

    ee_unit_matrix(work);
    ee_vu0_rot_matrix_x(matrix, work, angles[0]);
    ee_vu0_rot_matrix_z(work, matrix, angles[2]);
    ee_vu0_rot_matrix_y(matrix, work, angles[1]);
}
