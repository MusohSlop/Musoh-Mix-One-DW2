#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
#define TB_FRAMES 150
#else
#define TB_FRAMES 180
#endif
#if DW2_REGION >= DW2_REGION_EU
#define TB_SPIN 0.0418879017f
#else
#define TB_SPIN 0.034906585f
#endif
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
#if DW2_REGION >= DW2_REGION_EU
    view->fb0 = TB_SPIN;
    view->fac = 500.0f;
#else
    view->fac = 500.0f;
    view->fb0 = TB_SPIN;
#endif
    view->mode = TB_FRAMES;
    view->pos.v.y = target[1];
    view->fov = 41.539f;
}
