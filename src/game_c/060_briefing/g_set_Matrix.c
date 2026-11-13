/* briefing.c: g_set_Matrix -- m = Trans(trans) * Rot(rot) * Scale(scale) */
#include "ee_macros.h"
#include "060_briefing.h"

void g_set_Matrix(float m[4][4], float *rot, float *trans, float scale)
{
    float s[4];

    ee_unit_matrix(m);
    s[0] = scale;
    s[1] = scale;
    s[2] = scale;
    s[3] = 1.0f;
    ScaleMatrix(m, s);
    sceVu0RotMatrix(m, m, rot);
    sceVu0TransMatrix(m, m, trans);
}
