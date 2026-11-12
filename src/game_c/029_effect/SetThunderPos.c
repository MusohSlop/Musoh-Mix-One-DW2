#include "ee_macros.h"
#include "029_effect.h"

void SetThunderPos(Sheet *sheet)
{
    sceVu0FMATRIX matrix;
    sceVu0FVECTOR offset;
    sceVu0FVECTOR view;

    offset[0] = 1.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    GetViewRot(view);
    ee_unit_matrix(matrix);
    ee_vu0_rot_matrix_z(matrix, matrix, sheet->phase);
    ee_vu0_rot_matrix_x(matrix, matrix, view[0]);
    ee_vu0_rot_matrix_y(matrix, matrix, view[1]);
    sceVu0ApplyMatrix(offset, matrix, offset);
    sceVu0ScaleVector(offset, offset, sheet->length);
    offset[3] = 0.0f;
    ee_vadd_xyzw(&sheet->position, &sheet->anchor, offset);
    sheet->rotation.v[2] = sheet->phase;
}
