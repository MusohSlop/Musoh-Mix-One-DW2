#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define DW2_DEAD_FRAMES 240
#else
#define DW2_DEAD_FRAMES 288
#endif
#include "004_view.h"

extern void RangeOfView_Target(View *view, VuVector target);

void DeadOfView_Target(VuVector target)
{
    View *view = &GameView;
    VuVector p;
    VuVector d;
    float dist;

    if (ViewDebFlag)
        return;
    if (ee_vu0_dist3d(target, &view->pos) < 200.0f)
        return;
    ee_vsub_xyzw(d, &view->pos, target);
    sceVu0Normalize(d, d);
    sceVu0ScaleVector(p, d, 200.0f);
    ee_vadd_xyzw(p, p, target);
    dist = ee_vu0_dist3d(p, &view->pos);
    if (view->ia0 == 0)
        view->ia0 = DW2_DEAD_FRAMES;
    else if ((unsigned int)view->ia0 > DW2_DEAD_FRAMES)
        view->ia0 = DW2_DEAD_FRAMES;
    dist *= ((-1.0f) / ((float)(unsigned int)view->ia0));
    sceVu0ScaleVector(d, d, dist);
    ee_vadd_xyzw(&view->pos, &view->pos, d);
    view_rt2atp(view);
    RangeOfView_Target(view, target);
    ee_copy16(&view->v70, target);
}
