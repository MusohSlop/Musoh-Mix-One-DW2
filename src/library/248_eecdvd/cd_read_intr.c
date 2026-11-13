#include "248_eecdvd.h"

typedef struct {               /* unaligned head/tail bytes of a read, sent back by cdvdfsv */
    int size1;                 /* 0x00 */
    int size2;                 /* 0x04 */
    unsigned char *dest1;      /* 0x08 */
    unsigned char *dest2;      /* 0x0c */
    unsigned char buf1[64];    /* 0x10 */
    unsigned char buf2[64];    /* 0x50 */
} CdReadIntrData;

void cd_read_intr(void *rdata)
{
    CdReadIntrData *d = CD_UNCACHED(rdata);
    unsigned char *dst;
    int i;

    if (d->size1 > 0) {
        dst = d->dest1;
        for (i = 0; i < d->size1; i++)
            dst[i] = d->buf1[i];
    }
    if (d->size2 > 0) {
        dst = d->dest2;
        for (i = 0; i < d->size2; i++)
            dst[i] = d->buf2[i];
    }
    cd_callback((void *)&sceCdCbfunc_num);
}
