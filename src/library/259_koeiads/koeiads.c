#include "259_koeiads.h"

static int gInitialized = 0;
static int buff[112] __attribute__((aligned(64)));
static sceSifClientData gCd;

#define SBUF(i) buff[64 + (i)]
#define RBUF(i) buff[80 + (i)]

void kadsSifEndFunc(void *data)
{
    giKoeiAdsStatus = *(int *)data;
}

int kadsWaitRpcReady(int wait)
{
    if (!gInitialized)
        return -10;
    while (sceSifCheckStatRpc(&gCd)) {
        if (!wait)
            return -1;
    }
    return 0;
}

int kadsRemote(int wait, int fno, int size)
{
    int ret;

    ret = kadsWaitRpcReady(wait);
    if (ret)
        return ret;
    ret = sceSifCallRpc(&gCd, fno, 1, &SBUF(0), size, &RBUF(0), 12, wait ? 0 : kadsSifEndFunc, &RBUF(1));
    if (wait)
        kadsWaitRpcReady(1);
    if (ret == 0) {
        if (wait) {
            giKoeiAdsStatus = RBUF(1);
            ret = RBUF(0);
        } else if (fno == 0x9905) {
            giKoeiAdsStatus |= 5;
        }
    } else {
        RBUF(0) = -99;
        ret = -99;
    }
    return ret;
}

int koeiAdsInit(int arg)
{
    volatile int i;

    if (gInitialized)
        return 0;
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&gCd, 0x40000099, 0) < 0)
            return -99;
        i = 10000;
        while (i)
            i--;
    } while (gCd.serve == 0);
    FlushCache(0);
    gInitialized = 1;
    SBUF(0) = arg;
    return kadsRemote(1, 0x9900, 4);
}

int koeiAdsGetRemoteStatus(void)
{
    int ret;

    if ((ret = kadsWaitRpcReady(0)) != 0)
        return ret;
    return RBUF(0);
}

int koeiAdsAlloc(int wait, int a, int b, int c)
{
    int ret;

    if ((ret = kadsWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = a;
    SBUF(1) = b;
    SBUF(2) = c;
    return kadsRemote(wait, 0x9901, 12);
}

int koeiAdsFree(int wait)
{
    return kadsRemote(wait, 0x9902, 0);
}

int koeiAdsDefChannel(int wait, int a, int b, int c)
{
    int ret;

    if ((ret = kadsWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = a;
    SBUF(1) = b;
    SBUF(2) = c;
    return kadsRemote(wait, 0x9903, 12);
}

int koeiAdsDefCdRMode(int wait, u_char a, u_char b)
{
    int ret;

    if ((ret = kadsWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = a;
    SBUF(1) = b;
    return kadsRemote(wait, 0x9904, 8);
}

int koeiAdsPlay(int wait, u_int flags, int a, char *name, int b)
{
    int ret;
    int len;
    char *src, *dst;

    if ((ret = kadsWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(1) = a;
    SBUF(2) = b;
    SBUF(0) = flags;
    if (flags & 3) {
        src = name;
        dst = (char *)&SBUF(3);
        for (len = 0; len < 52; len++) {
            if ((*dst++ = *src++) == 0)
                break;
        }
        if (len >= 52)
            return -2;
    } else {
        SBUF(3) = (u_int)name;
        len = 4;
    }
    return kadsRemote(wait, 0x9905, len + 12);
}

int koeiAdsStop(int wait)
{
    return kadsRemote(wait, 0x9906, 0);
}

int koeiAdsPause(int wait)
{
    return kadsRemote(wait, 0x9907, 0);
}

int koeiAdsResume(int wait)
{
    return kadsRemote(wait, 0x9908, 0);
}

int koeiAdsSetLoop(int wait, int loop)
{
    int ret;

    if ((ret = kadsWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = loop;
    return kadsRemote(wait, 0x990a, 4);
}

int koeiAdsSetVolume(int wait, int vol)
{
    int ret;

    if ((ret = kadsWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = vol;
    return kadsRemote(wait, 0x9909, 4);
}

int koeiAdsGetStatus(int wait)
{
    int ret = kadsRemote(wait, 0x990d, 0);
    if (ret < 0)
        return ret;
    return giKoeiAdsStatus;
}

int koeiAdsGetTransTime(int wait)
{
    return kadsRemote(wait, 0x990e, 0);
}

int koeiAdsLock(int wait)
{
    return kadsRemote(wait, 0x990b, 0);
}

int koeiAdsUnlock(int wait)
{
    return kadsRemote(wait, 0x990c, 0);
}

int koeiAdsHostTransInit(int *pos)
{
    int ret = kadsRemote(1, 0x990f, 0);
    *pos = RBUF(2);
    return ret;
}

int koeiAdsHostTransTerm(void)
{
    return kadsRemote(1, 0x9911, 0);
}

int koeiAdsHostTransSetInfo(int a, int b)
{
    int ret;

    if ((ret = kadsWaitRpcReady(1)) != 0)
        return ret;
    SBUF(0) = a;
    SBUF(1) = b;
    return kadsRemote(1, 0x9910, 8);
}

int koeiAdsHostTransStart(void)
{
    return kadsRemote(1, 0x9912, 0);
}

int koeiAdsHostTransStop(void)
{
    return kadsRemote(1, 0x9913, 0);
}

int koeiAdsHostTransGetBufPos(int *pos)
{
    int ret = kadsRemote(1, 0x9914, 0);
    *pos = RBUF(2);
    return ret;
}

int koeiAdsHostTransNotify(int a)
{
    int ret;

    if ((ret = kadsWaitRpcReady(1)) != 0)
        return ret;
    SBUF(0) = a;
    return kadsRemote(1, 0x9915, 4);
}

int koeiAdsStrInit(int a, int b, int c)
{
    int ret;

    if ((ret = kadsWaitRpcReady(1)) != 0)
        return ret;
    SBUF(0) = a;
    SBUF(1) = b;
    SBUF(2) = c;
    return kadsRemote(1, 0x9916, 12);
}

int koeiAdsStrStop(void)
{
    return kadsRemote(1, 0x9917, 0);
}

int koeiAdsStrStart(u_int flags, int a, char *name)
{
    int ret;
    int len;
    char *src, *dst;

    if ((ret = kadsWaitRpcReady(1)) != 0)
        return ret;
    SBUF(1) = a;
    SBUF(0) = flags;
    if (flags & 3) {
        src = name;
        dst = (char *)&SBUF(2);
        for (len = 0; len < 52; len++) {
            if ((*dst++ = *src++) == 0)
                break;
        }
        if (len >= 52)
            return -2;
    } else {
        SBUF(2) = (u_int)name;
        len = 4;
    }
    return kadsRemote(1, 0x9918, len + 8);
}

int koeiAdsStrRead(int a, int b, int c, int *res)
{
    int ret;

    if ((ret = kadsWaitRpcReady(1)) != 0)
        return ret;
    SBUF(0) = a;
    SBUF(1) = b;
    SBUF(2) = c;
    FlushCache(0);
    ret = kadsRemote(1, 0x9919, 12);
    *res = RBUF(2);
    return ret;
}

int koeiAdsStrWait(int a)
{
    int ret;

    if ((ret = kadsWaitRpcReady(1)) != 0)
        return ret;
    SBUF(0) = a;
    return kadsRemote(1, 0x991a, 4);
}

int koeiAdsQueryMemSize(void)
{
    return kadsRemote(1, 0x991b, 0);
}

int koeiAdsQueryTotalFreeMemSize(void)
{
    return kadsRemote(1, 0x991c, 0);
}

int koeiAdsQueryMaxFreeMemSize(void)
{
    return kadsRemote(1, 0x991d, 0);
}
