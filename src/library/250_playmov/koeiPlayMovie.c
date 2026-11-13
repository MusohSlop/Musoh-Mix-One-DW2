#include "250_playmov.h"

int koeiPlayMovie(int a0, int a1, int a2, unsigned char a3, int (*abortFunc)(void), int abortArg, int a6, int a7)
{
    int ret;

    ret = initAll(a0, a1, a2, a3, (int)abortFunc, a6, a7);
    if (ret == 0) {
        pPlayMovWork->abortFunc = abortFunc;
        pPlayMovWork->abortArg = abortArg;
        ret = readMpeg(a0, &pPlayMovWork->videoDec, &pPlayMovWork->readBuf, pPlayMovWork->strMode);
    }
    termAll();
    return ret;
}
