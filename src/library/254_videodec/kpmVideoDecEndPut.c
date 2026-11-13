#include "254_videodec.h"

void kpmVideoDecEndPut(VideoDec *vd, int size)
{
    kpmViBufEndPut(&vd->vibuf, size);
}
