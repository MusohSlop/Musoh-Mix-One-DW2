#include "371_filestub.h"

void fs_read_intr(void *param)
{
    FsReadAlign *p;
    unsigned char *d;
    int i;

    p = FS_UNCACHED(param);
    if (p->size1 > 0) {
        d = p->dest1;
        for (i = 0; i < p->size1; i++)
            d[i] = p->buf1[i];
    }
    if (p->size2 > 0) {
        d = p->dest2;
        for (i = 0; i < p->size2; i++)
            d[i] = p->buf2[i];
    }
}
