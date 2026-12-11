#include "288_mpeg.h"

int sceMpegIsRefBuffEmpty(sceMpeg *mp)
{
    return mp->sys->nDecoded == 0;
}
