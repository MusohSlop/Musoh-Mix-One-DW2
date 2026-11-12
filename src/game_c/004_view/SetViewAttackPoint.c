#include "004_view.h"

void SetViewAttackPoint(View *view, VuVector target, VuVector dir)
{
    VuVector off;
    ViewVec at, tmp;
    VuVector hit, norm, d;
    float dx, dy, dz, dist;

    dir[1] = 0.0f;
    dir[0] += dir[2] * 0.1f;
    sceVu0Normalize(dir, dir);
    sceVu0ScaleVector(off, dir, 300.0f);
    ee_vadd_xyzw(&at, target, off);
    if (ColliSetTransparent(view, target, at.f, hit, norm, 1))
        ee_copy16(&at, hit);
    else {
        int ground = 1;
        int *groundp = &ground;

        at.v.y = get_height2(at.f, norm, &groundp, 1);
    }
    if (target[1] + 50.0f < at.v.y)
        at.v.y = target[1];
    at.v.y += -30.0f;
    ee_copy16(&tmp, target);
    GameView.pos = at;
    /* The original evaluates the angle pair twice: the first results are discarded and the
       second pass reuses the first pass's components (no reload after the second VSUB). */
    ee_vsub_xyzw(d, &GameView.at, &GameView.pos);
    dx = d[0];
    dz = d[2];
    dist = ee_vu0_sqrt(dx * dx + dz * dz);
    dy = d[1];
    ee_vu0_atan2(dy, dist);
    ee_vu0_atan2(dx, dz);
    GameView.at = tmp;
    ee_vsub_xyzw(d, &GameView.at, &GameView.pos);
    dist = ee_vu0_sqrt(dx * dx + dz * dz);
    GameView.rot.v.x = -ee_vu0_atan2(dy, dist);
    GameView.rot.v.y = ee_vu0_atan2(dx, dz);
}
