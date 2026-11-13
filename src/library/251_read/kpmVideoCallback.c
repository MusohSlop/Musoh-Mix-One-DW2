#include "251_read.h"

int kpmVideoCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
    ReadBuf *rb = data;
    unsigned char *pd0, *pd1;
    int d0, d1;
    unsigned char *ps0;
    unsigned int s0, s1, len;
    int ret;

    ps0 = str->data;
    len = str->len;
    s0 = rb->data + rb->size - ps0;
    if (len < s0)
        s0 = len;
    s1 = len - s0;
    kpmVideoDecBeginPut(&pPlayMovWork->videoDec, &pd0, &d0, &pd1, &d1);
    ret = copy2area(READ_UNCACHED(pd0), d0, READ_UNCACHED(pd1), d1, ps0, s0, rb->data, s1);
    if (ret > 0)
        kpmVideoDecPutTs(&pPlayMovWork->videoDec, str->pts, str->dts, pd0, ret);
    kpmVideoDecEndPut(&pPlayMovWork->videoDec, ret);
    return ret > 0;
}
