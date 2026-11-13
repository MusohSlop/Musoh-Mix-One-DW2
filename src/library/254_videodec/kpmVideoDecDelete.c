#include "254_videodec.h"

int kpmVideoDecDelete(VideoDec *vd)
{
    kpmViBufDelete(&vd->vibuf);
    sceMpegDelete(&vd->mpeg);
    return 1;
}
