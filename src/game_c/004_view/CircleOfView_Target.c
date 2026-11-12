#include "004_view.h"

void CircleOfView_Target(View *view, VuVector target, float ang)
{
    VuVector v;
    VuVector normal;
    VuVector d;
    int ground;
    int *groundp;
    float r = view->fac;
    float y, dist, dx, dz;

    ee_copy16(v, &view->zd);
    sceVu0Normalize(v, v);
    ang += ee_vu0_atan2(v[0], v[2]) - 3.1415927f;
    y = view->pos.v.y;
    v[0] = ee_vu0_sin(ang) * r;
    v[1] = 0.0f;
    v[2] = ee_vu0_cos(ang) * r;
    v[3] = 0.0f;
    ee_vadd_xyzw(&view->pos, target, v);
    view->pos.v.y = y;
    groundp = &ground;
    ground = 1;
    y = get_height2(view->pos.f, normal, &groundp, 1) - 30.0f;
    if (y < view->pos.v.y)
        view->pos.v.y = y;
    ee_vsub_xyzw(d, &view->at, &view->pos);
    dx = d[0];
    dz = d[2];
    dist = ee_vu0_sqrt(dx * dx + dz * dz);
    view->rot.v.x = -ee_vu0_atan2(d[1], dist);
    view->rot.v.y = ee_vu0_atan2(dx, dz);
    if (view->mode == 1)
        PushOfViewData();
}
