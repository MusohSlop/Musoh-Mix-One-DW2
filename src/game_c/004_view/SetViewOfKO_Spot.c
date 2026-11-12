#include "004_view.h"

void SetViewOfKO_Spot(VuVector target, VuVector dir)
{
    View *view = &GameView;
    View *dst;
    int index;

    if (ViewDebFlag)
        return;
    if (StackViewID >= 4)
        StackViewID = 3;
    index = StackViewID;
    dst = &StackView[index];
    COPY_VIEW(dst, view);
    StackViewID = index + 1;
    view->mode = 20;
    view->fov = 41.539f;
    view->fac = 0.0f;
    SetViewAttackPoint(view, target, dir);
}
