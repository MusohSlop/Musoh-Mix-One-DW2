#include "254_videodec.h"

int kpmVideoDecCreate(VideoDec *vd, unsigned char *mpegWork, int mpegWorkSize, void *data, void *tag,
                      int tagSize, TimeStamp *pts, int n_pts)
{
    sceMpegCreate(&vd->mpeg, mpegWork, mpegWorkSize);
    sceMpegAddCallback(&vd->mpeg, 0, mpegError, 0);
    sceMpegAddCallback(&vd->mpeg, 1, mpegNodata, 0);
    sceMpegAddCallback(&vd->mpeg, 2, mpegStopDMA, 0);
    sceMpegAddCallback(&vd->mpeg, 3, mpegRestartDMA, 0);
    sceMpegAddCallback(&vd->mpeg, 4, mpegBackground, 0);
    sceMpegAddCallback(&vd->mpeg, 5, (sceMpegCallback)mpegTS, 0);
    kpmVideoDecReset(vd);
    kpmViBufCreate(&vd->vibuf, data, tag, tagSize, pts, n_pts);
    return 1;
}
