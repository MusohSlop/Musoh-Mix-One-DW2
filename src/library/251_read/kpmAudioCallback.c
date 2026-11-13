#include "251_read.h"

int kpmAudioCallback(sceMpeg *mp, sceMpegCbDataStr *str, void *data)
{
    ReadBuf *rb = data;
    unsigned char *pd0, *pd1;
    int d0, d1;
    unsigned char *ps0;
    unsigned char *end;
    int s0, s1, len;
    int ret;

    ps0 = str->data + 4;
    len = str->len - 4;
    end = rb->data + rb->size;
    if (ps0 >= end)
        ps0 -= rb->size;
    s0 = end - ps0;
    if (len < s0)
        s0 = len;
    s1 = len - s0;
    kpmAudioDecBeginPut(&pPlayMovWork->audioDec, &pd0, &d0, &pd1, &d1);
    ret = copy2area(pd0, d0, pd1, d1, ps0, s0, rb->data, s1);
    kpmAudioDecEndPut(&pPlayMovWork->audioDec, ret);
    return ret > 0;
}
