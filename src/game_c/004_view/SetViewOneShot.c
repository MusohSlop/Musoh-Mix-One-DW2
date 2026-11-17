#include "004_view.h"

void SetViewOneShot(View *view, VuVector target, VuVector dir, float angle, float height_offset)
{
    VuVector v;
    ViewVec hit;
    float a;

    a = dir[1] + angle;
    if (ee_fabs_mask(a) > 6.2831855f)
        a -= (int)ee_div_s(a, 6.2831855f) * 6.2831855f;
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    v[0] = ee_vu0_sin(a);
    v[1] = 0.0f;
    v[2] = ee_vu0_cos(a);
    v[3] = 0.0f;
    sceVu0ScaleVector(v, v, -250.0f);
    ee_vadd_xyzw(&view->pos, target, v);
    if (height_offset > 100.0f) {
        {
        VuVector norm;
        int ground;
        int *groundp;

        groundp = &ground;
        ground = 1;
        view->pos.v.y = get_height2(view->pos.f, norm, &groundp, 1);
        }
        {
        VuVector norm;
        if (ColliSetTransparent(view, target, view->pos.f, hit.f, norm, 1))
            ee_copy16_split(&view->pos, &hit);
        }
    } else {
        VuVector norm;
        if (ColliSetTransparent(view, target, view->pos.f, hit.f, norm, 1)) {
            hit.v.y -= ee_vu0_dist2d(&hit, &view->pos);
            ee_copy16(&view->pos, &hit);
        } else {
            int ground = 1;
            int *groundp = &ground;

            view->pos.v.y = get_height2(view->pos.f, norm, &groundp, 1);
        }
        view->pos.v.y += height_offset;
        if (target[1] < view->pos.v.y)
            view->pos.v.y = target[1] + height_offset;
    }
    ee_copy16(&view->at, target);
    view_atp2rt(view);
}
