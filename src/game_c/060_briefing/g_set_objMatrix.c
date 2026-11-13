/* briefing.c: g_set_objMatrix -- object matrix (as g_set_Matrix) plus its normal light matrix */
#include "ee_macros.h"
#include "060_briefing.h"

void g_set_objMatrix(float m[4][4], float *rot, float *trans, float light[4][4], float scale)
{
    float work[4][4] __attribute__((aligned(16)));
    float unit[4][4] __attribute__((aligned(16)));
    float normal[4][4] __attribute__((aligned(16)));

    bri_set_matrix(m, rot, trans, scale);
    ee_unit_matrix(unit);
    sceVu0RotMatrix(work, unit, rot);
    sceVu0NormalLightMatrix(normal, bf_light0, bf_light1, bf_light2);
    sceVu0MulMatrix(light, normal, work);
}
