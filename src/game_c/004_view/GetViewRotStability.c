#include "004_view.h"

void GetViewRotStability(ViewVec *out)
{
    View *base = &GameView;
    View *view = base;

    if (StackViewID)
        view = &StackView[StackViewID - 1];
    if (base->mode) {
        if (!(gGameMode & 0x400)) {
            ee_copy16(out, &view->rot);
            return;
        }
    }
    ee_copy16(out, &base->rot);
}
