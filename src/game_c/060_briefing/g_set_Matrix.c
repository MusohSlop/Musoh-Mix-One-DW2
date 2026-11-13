/* briefing.c: g_set_Matrix -- m = Trans(trans) * Rot(rot) * Scale(scale) */
#include "ee_macros.h"
#include "060_briefing.h"

void g_set_Matrix(float m[4][4], float *rot, float *trans, float scale)
{
    bri_set_matrix(m, rot, trans, scale);
}
