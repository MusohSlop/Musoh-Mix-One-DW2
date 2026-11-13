#include "254_videodec.h"

int kpmVideoDecIsFlushed(VideoDec *vd)
{
    return kpmVideoDecInputCount(vd) == 0 && sceMpegIsRefBuffEmpty(&vd->mpeg);
}
