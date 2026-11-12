#include "004_view.h"

/* Rotation + position -> look-at point dist units along the view axis. */
void View_rt2atpII(View *view, float dist)
{
    VuVector dir;
    VuMatrix m;

    memset(dir, 0, sizeof(dir));
    dir[2] = dist;
    ee_unit_matrix(m);
    ee_vu0_rot_matrix_z(m, m, view->rot.v.z);
    ee_vu0_rot_matrix_x(m, m, view->rot.v.x);
    ee_vu0_rot_matrix_y(m, m, view->rot.v.y);
    sceVu0ApplyMatrix(dir, m, dir);
    ee_vadd_xyzw(&view->at, &view->pos, dir);
}
