#include "254_videodec.h"

int kpmVideoDecSetStream(VideoDec *vd, int strType, int ch, void *cb, void *data)
{
    sceMpegAddStrCallback(&vd->mpeg, strType, ch, cb, data);
    return 1;
}
