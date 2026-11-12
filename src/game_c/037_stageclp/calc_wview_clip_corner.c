#include "037_stageclp.h"

/* World-space corners of the far clip plane (view-space corners times GsVWMATRIX). */
void calc_wview_clip_corner(VuMatrix out)
{
    VuVector corner;
    VuMatrix m;
    float half = GetViewFov() * 0.5f;
    float z = Far_plus + 5000.0f;
    float x = z * tanf(half);
    float y = z / PROJECTION * (gResV + 2);

    ee_unit_matrix(m);
    corner[0] = x;
    corner[1] = y;
    corner[2] = z;
    corner[3] = 1.0f;
    ee_copy16(m[0], corner);
    m[0][0] = -x;
    m[0][1] = 0.0f;
    ee_copy16(m[1], corner);
    m[1][1] = 0.0f;
    ee_copy16(m[2], corner);
    m[2][0] = -x;
    ee_copy16(m[3], corner);
    sceVu0MulMatrix(out, GsVWMATRIX, m);
}
