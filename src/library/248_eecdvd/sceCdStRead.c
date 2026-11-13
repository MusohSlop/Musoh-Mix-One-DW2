#include "248_eecdvd.h"

int sceCdStRead(unsigned int sectors, unsigned int *buf, unsigned int mode, unsigned int *err)
{
    unsigned int ret, size, e, last, rsize, req;

    req = sectors;

    if (CD_debug > 0)
        printf("sceCdStRead call read size= %d mode= %d\n", sectors, mode);
    last = 0;
    rsize = 0;
    sceSifWriteBackDCache(buf, sectors << 11);
    if (mode) {
        do {
        ret = sceCdStream(0, req - rsize, (unsigned char *)buf + (rsize << 11), 2, &dum_mode);
        size = ret & 0xffff;
        e = ret >> 16;
        rsize += size;
        if (e) {
            last = e;
            if (CD_debug > 0)
                printf("sceCdStRead BLK Read cur_size= %d read_size= %d req_size= %d err 0x%x\n", rsize, size, req, e);
        }
        } while (rsize != req && (e == 0 || size != 0));
        if (CD_debug > 0)
            printf("sceCdStRead BLK Read Ended\n");
        *err = last;
    } else {
        ret = sceCdStream(0, sectors, buf, 2, &dum_mode);
        e = ret >> 16;
        rsize = ret & 0xffff;
        *err = e;
    }
    return rsize;
}
