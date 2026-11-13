#include "254_videodec.h"

int kpmVideoDecReset(VideoDec *vd)
{
    vd->state = 0;
    return 1;
}
