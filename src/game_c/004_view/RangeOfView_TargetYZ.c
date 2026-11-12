#include "004_view.h"

void RangeOfView_TargetYZ(View *view, VuVector target)
{
    VuVector d;
    float y;

    ee_vsub_xyzw(d, target, &view->pos);
    sceVu0ApplyMatrix(d, GsWVMATRIX, d);
    sceVu0Normalize(d, d);
    y = d[1];
    if (ee_fabs_mask(y) > MAX_YZANG) {
        if (y > 0.0f)
            y -= MAX_YZANG;
        else
            y += MAX_YZANG;
        view->rot.v.x -= y;
    }
    view->rot.v.x = wrap_angle(view->rot.v.x);
    view_rt2atp(view);
}
