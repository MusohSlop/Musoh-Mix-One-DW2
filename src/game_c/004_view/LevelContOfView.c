#include "004_view.h"

extern struct {
    char prefix[0x3e91];
    unsigned char stage;        /* 0x3e91 */
} maindata;

void LevelContOfView(View *view, VuVector target, float off, float range)
{
    VuVector normal;
    VuVector d;
    float h, dy, ang, lim, py, ty;

    ee_vsub_xyzw(d, target, &view->pos);
    d[1] = 0.0f;
    sceVu0Normalize(d, d);
    sceVu0ScaleVector(d, d, 300.0f);
    ee_vadd_xyzw(d, d, target);
    d[0] = (int)d[0];
    d[1] += -200.0f;
    d[2] = (int)d[2];
    {
        int ground = 1;
        int *groundp = &ground;

        h = get_height2(target, normal, &groundp, 1);
    }
    {
        int ground = 1;
        int *groundp = &ground;

        dy = get_height2(d, normal, &groundp, 1);
    }
    if (maindata.stage != 0 && maindata.stage != 2 && maindata.stage != 5) {
        if (h == 0.0f)
            h = target[1];
        if (dy == 0.0f)
            dy = target[1];
    }
    dy = h - dy;
    if (dy > 100.0f)
        dy = 100.0f;
    else {
        lim = maindata.stage == 4 ? -10.0f : -400.0f;
        if (dy < lim)
            dy = lim;
    }
    ang = ee_vu0_atan2(dy, 300.0f) + -0.2923426628112793f;
    py = view->pos.v.y;
    ty = target[1];
    dy = off + dy;
    if (ee_fabs_mask(py - ty - dy) > 15.0f
        || ee_fabs_mask(ang - view->rot.v.x) > 0.01745329424738884f)
        view->i98 = 35;
    else
        view->i98 = 0;
    if (view->i98) {
        view->pos.v.y = py + ((ty + dy - py) / ((float)(unsigned int)view->i98));
        if (ee_vu0_dist2d(&view->pos, target) > range) {
            view->rot.v.x += ((ang - view->rot.v.x) / ((float)(unsigned int)view->i98));
            view_rt2atp(view);
        }
        view->i98--;
    }
}
