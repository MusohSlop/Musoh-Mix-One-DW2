#include "287_pack.h"

int sceMpegDemuxPss(sceMpeg *mp, u_char *pss, int size)
{
    return sceMpegDemuxPssRing(mp, pss, size, 0, -1);
}
