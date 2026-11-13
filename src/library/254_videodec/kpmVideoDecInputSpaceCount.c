#include "254_videodec.h"

int kpmVideoDecInputSpaceCount(VideoDec *vd)
{
    unsigned char *ptr0, *ptr1;
    int len0, len1;

    kpmVideoDecBeginPut(vd, &ptr0, &len0, &ptr1, &len1);
    return len0 + len1;
}
