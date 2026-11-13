#include "254_videodec.h"

int kpmVideoDecAbort(VideoDec *vd)
{
    vd->state = 1;
    return 1;
}
