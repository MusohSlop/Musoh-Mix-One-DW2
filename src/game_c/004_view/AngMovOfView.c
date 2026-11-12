#include "004_view.h"

static __inline__ float wrap_angle(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

void AngMovOfView(void)
{
    View *view = &GameView;

    if (pad_data & 0x100000)
        view->rot.v.x += 0.017453292f;
    else if (pad_data & 0x400000)
        view->rot.v.x += -0.017453292f;
    if (pad_data & 0x200000)
        view->rot.v.y += 0.017453292f;
    else if (pad_data & 0x800000)
        view->rot.v.y += -0.017453292f;
    view->rot.v.x = wrap_angle(view->rot.v.x);
    view->rot.v.y = wrap_angle(view->rot.v.y);
    view_rt2atp(view);
}
