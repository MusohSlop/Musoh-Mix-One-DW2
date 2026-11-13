#include "254_videodec.h"

void kpmVideoDecBeginPut(VideoDec *vd, unsigned char **ptr0, int *len0, unsigned char **ptr1, int *len1)
{
    kpmViBufBeginPut(&vd->vibuf, ptr0, len0, ptr1, len1);
}
