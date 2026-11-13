#include "254_videodec.h"

int kpmVideoDecPutTs(VideoDec *vd, long pts_val, long dts_val, unsigned char *start, int len)
{
    TimeStamp ts;
    ts.pts = pts_val;
    ts.dts = dts_val;
    ts.pos = start - *(unsigned char **)&vd->vibuf;
    ts.len = len;
    return kpmViBufPutTs(&vd->vibuf, &ts);
}
