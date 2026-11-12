#include "004_view.h"

int BowOfView_Target(VuVector bow, VuVector rot)
{
    ViewVec pos, at;
    VuVector dir;
    VuMatrix m;
    VuVector d;
    float dx, dy, dz, dist, rx, ry;

    GameView.i9c = 0;
    GameView.ia0 = 0;
    if (ViewDebFlag)
        return 0;
    if (GameView.mode)
        return 0;
    GameView.fov = 41.539f;
    dir[0] = 0.0f;
    dir[1] = 0.0f;
    dir[2] = 1.0f;
    dir[3] = 1.0f;
    ee_copy16(&GameView.v70, bow);
    rx = rot[0];
    if (rx > 3.1415927f)
        rx -= 6.2831855f;
    else if (rx < -3.1415927f)
        rx += 6.2831855f;
    rot[0] = rx;
    ry = rot[1];
    if (ry > 3.1415927f)
        ry -= 6.2831855f;
    else if (ry < -3.1415927f)
        ry += 6.2831855f;
    rot[1] = ry;
    ee_unit_matrix(m);
    ee_vu0_rot_matrix_x(m, m, rot[0]);
    ee_vu0_rot_matrix_y(m, m, ry);
    sceVu0ApplyMatrix(dir, m, dir);
    sceVu0Normalize(dir, dir);
    sceVu0ScaleVector(at.f, dir, 295.0f);
    sceVu0ScaleVector(pos.f, dir, -5.0f);
    ee_vadd_xyzw(&at, bow, &at);
    ee_vadd_xyzw(&pos, bow, &pos);
    at.v.y -= 60.0f;
    pos.v.y -= 56.0f;
    GameView.at = at;
    /* Angle pair evaluated twice, second pass reusing the first pass's components. */
    ee_vsub_xyzw(d, &GameView.at, &GameView.pos);
    dx = d[0];
    dz = d[2];
    dist = ee_vu0_sqrt(dx * dx + dz * dz);
    dy = d[1];
    ee_vu0_atan2(dy, dist);
    ee_vu0_atan2(dx, dz);
    GameView.pos = pos;
    ee_vsub_xyzw(d, &GameView.at, &GameView.pos);
    dist = ee_vu0_sqrt(dx * dx + dz * dz);
    GameView.rot.v.x = -ee_vu0_atan2(dy, dist);
    GameView.rot.v.y = ee_vu0_atan2(dx, dz);
    return 1;
}
