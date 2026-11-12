#include "004_view.h"

void KeepViewDistHight(View *view, VuVector target, float distance)
{
    VuVector delta;
    float height = target[1];
    float length;

    ee_vsub_xyzw(delta, &view->pos, target);
    length = ee_vu0_sqrt(delta[0] * delta[0] + delta[2] * delta[2]);
    if (!(distance < length))
        height -= ee_vu0_sqrt(distance * distance - length * length);
    view->pos.v.y = height;
}
