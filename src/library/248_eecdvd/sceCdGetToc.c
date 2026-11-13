#include "248_eecdvd.h"

extern void *_gt_data[3];
extern unsigned char tocbf[2064];
extern void *memcpy(void *, const void *, unsigned int);

int sceCdGetToc(unsigned char *toc)
{
    int ret;

    if (ncmd_prechk() == 0)
        return 0;
    _gt_data[0] = tocbf;
    sceSifWriteBackDCache(tocbf, 2064);
    sceSifWriteBackDCache(_gt_data, 12);
    sceCdCbfunc_num = 3;
    if (sceSifCallRpc(&cdrd, 4, 0, _gt_data, 12, ncmdrdata, 8, 0, 0) < 0) {
        sceCdCbfunc_num = 0;
        SignalSema(ncmd_semid);
        return 0;
    }
    sceCdCbfunc_num = 0;
    ret = ncmdrdata[0];
    if (ncmdrdata[1] == 0)
        memcpy(toc, CD_UNCACHED(tocbf), 1024);
    else
        memcpy(toc, CD_UNCACHED(tocbf), 2064);
    SignalSema(ncmd_semid);
    return ret;
}
