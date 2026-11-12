#include "004_view.h"

void SetViewOfCharge_Spot(VuVector target, VuVector dir)
{
    View *view = &GameView;
    View *dst;
    int index;

    if (ViewDebFlag)
        return;
    if (rand() % 8 != 4)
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
    view->mode = 20;
    if (rand() % 2 == 1)
        SetViewOneShot(view, target, dir, 0.7853982f, -50.0f);
    else
        SetViewOneShot(view, target, dir, -0.7853982f, -50.0f);
}
