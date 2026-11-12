#include "004_view.h"

extern void SetView(void);

void RangeOfView_Target(View *view, VuVector target)
{
    VuVector d, t;
    float yaw, ry, x, y;

    ee_copy16(t, target);
    ee_vsub_xyzw(d, t, &view->pos);
    yaw = ee_vu0_atan2(d[0], d[2]);
    ry = view->rot.v.y;
    if (ee_fabs_mask(yaw - ry) > 1.5707964f) {
        if (ry > 0.0f)
            yaw += 6.2831855f;
        if (ry < 0.0f)
            yaw -= 6.2831855f;
    }
    if (ee_fabs_mask(yaw - view->rot.v.y) > 1.5707964f) {
        view->rot.v.y = wrap_angle(yaw);
        view_rt2atp(view);
        SetView();
    }
    sceVu0ApplyMatrix(d, GsWVMATRIX, d);
    sceVu0Normalize(d, d);
    x = d[0];
    if (ee_fabs_mask(x) > MAX_XZANG) {
        if (x > 0.0f)
            x -= MAX_XZANG;
        else
            x += MAX_XZANG;
        view->rot.v.y += x;
    }
    view->rot.v.x = wrap_angle(view->rot.v.x);
    y = d[1];
    if (ee_fabs_mask(y) > MAX_YZANG)
        view->rot.v.x -= y > 0.0f ? y - MAX_YZANG : y + MAX_YZANG;
    view->rot.v.y = wrap_angle(view->rot.v.y);
    view_rt2atp(view);
}
