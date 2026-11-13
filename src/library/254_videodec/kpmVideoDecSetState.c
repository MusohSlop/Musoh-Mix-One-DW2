#include "254_videodec.h"

int kpmVideoDecSetState(VideoDec *vd, int state)
{
    int old = vd->state;
    vd->state = state;
    return old;
}
