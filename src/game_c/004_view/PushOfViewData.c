#include "004_view.h"

void PushOfViewData(void)
{
    int index;
    View *dst;

    if (StackViewID >= 4)
        StackViewID = 3;
    index = StackViewID;
    dst = &StackView[index];
    COPY_VIEW(dst, &GameView);
    StackViewID = index + 1;
}
