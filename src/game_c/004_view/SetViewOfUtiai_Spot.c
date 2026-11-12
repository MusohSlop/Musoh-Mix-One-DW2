#include "004_view.h"

void SetViewOfUtiai_Spot(VuVector target, VuVector dir)
{
    View *view = &GameView;
    View *dst;
    int index;
    float dist;

    if (ViewDebFlag)
        return;
    if (view->mode == 0) {
        if (StackViewID >= 4)
            StackViewID = 3;
        index = StackViewID;
        dst = &StackView[index];
        COPY_VIEW_MODE0(dst, view);
        StackViewID = index + 1;
    }
    view->fov = 41.539f;
    view->mode = 30;
    dist = -600.0f;
    if (rand() % 2 == 1)
        dist = -50.0f;
    if (rand() % 2 == 1)
        SetViewOneShot(view, target, dir, 0.7853982f, dist);
    else
        SetViewOneShot(view, target, dir, 3.1415927f, dist);
}
