#include "249_libmc.h"

void mceIntrReadFixAlign(void *param)
{
    McReadAlign *p;
    unsigned char *d;
    int i;

    p = MC_UNCACHED(param);
    if (p->size1 != 0) {
        d = p->dest1;
        for (i = 0; i < p->size1; i++)
            *d++ = p->buf1[i];
    }
    if (p->size2 != 0) {
        d = p->dest2;
        for (i = 0; i < p->size2; i++)
            *d++ = p->buf2[i];
    }
}
