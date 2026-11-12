#include "004_view.h"

void InitCamPos(VuVector target, VuVector rot)
{
    static VuVector view_pos = { 0.0f, 0.0f, 500.0f, 0.0f };
    VuMatrix m;

    ee_unit_matrix(m);
    ee_vu0_rot_matrix_y(m, m, rot[1]);
    sceVu0ApplyMatrix(view_pos, m, view_pos);
    view_pos[1] = target[1] + 150.0f;
}
