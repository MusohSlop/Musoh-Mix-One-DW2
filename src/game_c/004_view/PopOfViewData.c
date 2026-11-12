#include "004_view.h"

void PopOfViewData(void)
{
    View *src;

    if (StackViewID) {
        src = &StackView[--StackViewID];
        COPY_VIEW(&GameView, src);
    }
}
