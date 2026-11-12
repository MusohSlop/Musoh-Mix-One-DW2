#include "004_view.h"

void SetViewOfTsubazeri(VuVector target)
{
    View *view = &GameView;
    View *dst;
    int index;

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
    view->fac = 500.0f;
    view->fb0 = 0.034906585f;
    view->mode = 180;
    view->pos.v.y = target[1];
    view->fov = 41.539f;
}
