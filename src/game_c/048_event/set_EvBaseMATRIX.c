/* event.c: set_EvBaseMATRIX -- event base frame = Trans(trans) * RotY(yang) */
#include "ee_macros.h"
#include "048_event.h"

extern float EvBaseMATRIX[4][4] __attribute__((aligned(16)));
extern float EvBaseYANG;
extern void sceVu0TransMatrix(float m0[4][4], float m1[4][4], float *tv);

void set_EvBaseMATRIX(float yang, float *trans)
{
    ee_unit_matrix(EvBaseMATRIX);
    ee_vu0_rot_matrix_y(EvBaseMATRIX, EvBaseMATRIX, yang);
    sceVu0TransMatrix(EvBaseMATRIX, EvBaseMATRIX, trans);
    EvBaseYANG = yang;
}
