#include "004_view.h"

void setGsWVMATRIX(View *view)
{
    static VuVector zd = { 0.0f, 0.0f, 1.0f, 0.0f };
    static VuVector yd = { 0.0f, 1.0f, 0.0f, 0.0f };
    VuMatrix m;

    ee_unit_matrix(m);
    ee_vu0_rot_matrix_z(m, m, view->rot.v.z);
    ee_vu0_rot_matrix_x(m, m, view->rot.v.x);
    ee_vu0_rot_matrix_y(m, m, view->rot.v.y);
    sceVu0ApplyMatrix(view->zd.f, m, zd);
    sceVu0ApplyMatrix(view->up.f, m, yd);
    sceVu0CameraMatrix(GsWVMATRIX, view->pos.f, view->zd.f, view->up.f);
}
