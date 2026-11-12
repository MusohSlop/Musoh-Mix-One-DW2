#include "ee_macros.h"
#include "058_mobcon.h"

void ResetGobjAndCobj(Gobj *gobj, Cobj *cobj, int mode)
{
    MobjMatrix work;
    float dx, dz;

    ee_unit_matrix(work);
    ee_vu0_rot_matrix_x(work, work, gobj->rot[0]);
    ee_vu0_rot_matrix_z(work, work, gobj->rot[2]);
    ee_vu0_rot_matrix_y(work, work, gobj->rot[1]);
    sceVu0TransMatrix(gobj->matrix, work, gobj->pos);
    gobj->block_x = (unsigned int)(gobj->pos[0] / 5000.0f);
    gobj->block_z = (unsigned int)(gobj->pos[2] / 5000.0f);
    dx = gobj->pos[0] - gobj->block_x * 5000.0f;
    dz = gobj->pos[2] - gobj->block_z * 5000.0f;
    gobj->cell_x = (unsigned int)(dx / 500.0f);
    gobj->cell_z = (unsigned int)(dz / 500.0f);
    UpdateCobj(cobj, mode);
}
