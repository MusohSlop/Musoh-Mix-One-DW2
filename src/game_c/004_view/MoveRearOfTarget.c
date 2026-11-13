#include "004_view.h"

void MoveRearOfTarget(View *view, VuVector target, VuVector dir, float dist, float rate)
{
    VuVector d;
    VuVector v;
    float cur, r, base, a, y, t, u;

    if (ViewDebFlag)
        return;
    if (view->mode)
        return;
    cur = ee_vu0_dist2d(target, &view->pos);
    r = (dist - cur) * rate + cur;
    ee_vsub_xyzw(d, &view->pos, target);
    base = ee_vu0_atan2(d[0], d[2]);
    a = dir[1] - base - 3.1415927f;
    if (ee_fabs_mask(a) > 6.2831855f)
        a -= (int)ee_div_s(a, 6.2831855f) * 6.2831855f;
    a = wrap_angle(a);
    if (ee_fabs_mask(a) < 0.06283186f)
        return;
    t = dir[1];
    v[0] = ee_vu0_sin(t);
    v[1] = 0.0f;
    v[2] = ee_vu0_cos(t);
    v[3] = 0.0f;
    sceVu0ScaleVector(v, v, -dist);
    ee_vadd_xyzw(v, target, v);
    u = a * rate + base;
    y = view->pos.v.y;
    view->pos.v.x = ee_vu0_sin(u) * r + target[0];
    view->pos.v.z = ee_vu0_cos(u) * r + target[2];
    view->pos.v.y = y + (y - y) * rate;
}
