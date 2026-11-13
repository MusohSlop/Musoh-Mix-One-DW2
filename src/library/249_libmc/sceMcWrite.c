#include "249_libmc.h"

int sceMcWrite(int fd, const void *buff, int size)
{
    int ret;
    unsigned int i;
    int pre;

    if (mcRunCmdNo)
        return mcRunCmdNo;
    if (mcClientID.serve == 0)
        return -100;
    sifParamOrd.fd = fd;
    if (size < 17) {
        sifParamOrd.origin = size;
        sifParamOrd.size = 0;
        sifParamOrd.buffer = 0;
    } else {
        pre = ((((unsigned int)buff - 1) & ~15) + 16) - (unsigned int)buff;
        sifParamOrd.origin = pre;
        sifParamOrd.size = size - pre;
        sifParamOrd.buffer = (char *)buff + pre;
    }
    for (i = 0; i < sifParamOrd.origin; i++)
        sifParamOrd.data[i] = ((const unsigned char *)buff)[i];
    FlushCache(0);
    ret = sceSifCallRpc(&mcClientID, 6, 1, &sifParamOrd, sizeof(sifParamOrd), retval, 4, 0, 0);
    if (ret == 0)
        mcRunCmdNo = 6;
    return ret;
}
