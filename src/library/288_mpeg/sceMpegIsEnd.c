#include "288_mpeg.h"

int sceMpegIsEnd(sceMpeg *mp)
{
    return mp->sys->isEnd;
}
