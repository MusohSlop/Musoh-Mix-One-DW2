#include "254_videodec.h"

void kpmVideoDecSetDecodeMode(VideoDec *vd, int ni, int np)
{
    sceMpegSetDecodeMode(&vd->mpeg, ni, np);
}
