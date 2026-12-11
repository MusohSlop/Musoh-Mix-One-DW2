#include "258_kessound.h"

static int gInitialized = 0;
static int buff[208] __attribute__((aligned(64)));
static sceSifClientData gCd;

#define SBUF(i) buff[64 + (i)]
#define RBUF(i) buff[192 + (i)]

int kssmWaitRpcReady(int wait)
{
    if (!gInitialized)
        return -10;
    while (sceSifCheckStatRpc(&gCd)) {
        if (!wait)
            return -1;
    }
    return 0;
}

int kssmRemote(int wait, int fno, int size)
{
    int ret;
    int rsize;

    ret = kssmWaitRpcReady(wait);
    if (ret)
        return ret;
    rsize = (fno == 0x9a0f) ? 20 : 4;
    ret = sceSifCallRpc(&gCd, fno, 1, &SBUF(0), size, &RBUF(0), rsize, 0, 0);
    if (wait)
        kssmWaitRpcReady(1);
    if (ret == 0) {
        if (wait)
            ret = RBUF(0);
    } else {
        RBUF(0) = -99;
        ret = -99;
    }
    return ret;
}

int kesSndInit(int arg)
{
    volatile int i;

    if (gInitialized)
        return 0;
    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&gCd, 0x4000009a, 0) < 0)
            return -99;
        i = 10000;
        while (i)
            i--;
    } while (gCd.serve == 0);
    FlushCache(0);
    gInitialized = 1;
    SBUF(0) = arg;
    return kssmRemote(1, 0x9a00, 4);
}

int kesSndGetRemoteStatus(void)
{
    int ret;

    if ((ret = kssmWaitRpcReady(0)) != 0)
        return ret;
    return RBUF(0);
}

int kesSndHSynChNoteOn(int wait, int port, u_char ch, u_char note, u_char vel)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = ch;
    SBUF(2) = note;
    SBUF(3) = vel;
    return kssmRemote(wait, 0x9a01, 16);
}

int kesSndHSynChNoteOff(int wait, int port, u_char ch, u_char note)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = ch;
    SBUF(2) = note;
    return kssmRemote(wait, 0x9a02, 12);
}

int kesSndHSynChVolume(int wait, int port, u_char ch, u_char vol)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = ch;
    SBUF(2) = vol;
    return kssmRemote(wait, 0x9a03, 12);
}

int kesSndHSynChPanpot(int wait, int port, u_char ch, u_char pan)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = ch;
    SBUF(2) = pan;
    return kssmRemote(wait, 0x9a04, 12);
}

int kesSndHSynChProgram(int wait, int port, u_char ch, u_char prog)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = ch;
    SBUF(2) = prog;
    return kssmRemote(wait, 0x9a05, 12);
}

int kesSndHSynVoiceTrans(int wait, int port, int a, int b)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = a;
    SBUF(2) = b;
    return kssmRemote(wait, 0x9a06, 12);
}

int kesSndHSynLoad(int wait, int port, int a, int b, int c, u_char d, u_char e)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = a;
    SBUF(2) = b;
    SBUF(3) = c;
    SBUF(4) = d;
    SBUF(5) = e;
    return kssmRemote(wait, 0x9a07, 24);
}

int kesSndHSynSetVolume(int wait, int port, int vol)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = vol;
    return kssmRemote(wait, 0x9a09, 8);
}

int kesSndHSynSetOutputMode(int wait, int mode)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = mode;
    return kssmRemote(wait, 0x9a08, 4);
}

int kesSndHSynAllNoteOff(int wait, int port)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    return kssmRemote(wait, 0x9a0a, 4);
}

int kesSndHSynAllSoundOff(int wait, int port)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    return kssmRemote(wait, 0x9a0b, 4);
}

int kesSndHSynResetAllController(int wait, int port)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    return kssmRemote(wait, 0x9a0c, 4);
}

int kesSndHSynSetEffectAttr(int wait, KesSndEffectAttr *attr)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    *(KesSndEffectAttr *)&SBUF(0) = *attr;
    return kssmRemote(wait, 0x9a0d, 24);
}

int kesSndHSynReserveVoice(int wait, int port, int voices)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = voices;
    return kssmRemote(wait, 0x9a0e, 8);
}

int kesSndHSynGetChStat(int wait, int port, KesSndChStat *stat)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    ret = kssmRemote(wait, 0x9a0f, 4);
    if (ret == 0) {
        if (!wait) {
            while (kesSndGetRemoteStatus() == -1)
                ;
        }
        *stat = *(KesSndChStat *)&RBUF(1);
    }
    return ret;
}

int kesSndMidiSetSynthPort(int wait, int port, int synth)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = synth;
    return kssmRemote(wait, 0x9a10, 8);
}

int kesSndMidiPlay(int wait, int port, int data)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = data;
    return kssmRemote(wait, 0x9a11, 8);
}

int kesSndMidiStop(int wait, int port)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    return kssmRemote(wait, 0x9a12, 4);
}

int kesSndMidiSetVolume(int wait, int port, int vol)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    SBUF(1) = vol;
    return kssmRemote(wait, 0x9a13, 8);
}

int kesSndMidiGetStat(int wait, int port)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = port;
    return kssmRemote(wait, 0x9a14, 4);
}

int kesSndSdProcBatch(int wait, void *cmds, u_int n)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    if (n >= 64)
        return -99;
    SBUF(0) = n;
    memcpy(&SBUF(1), cmds, n * 8);
    return kssmRemote(wait, 0x9a15, n * 8 + 4);
}

int kesSndSdProcBatchEx(int wait, void *cmds, u_int n, int ex)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    if (n >= 64)
        return -99;
    SBUF(1) = ex;
    SBUF(0) = n;
    memcpy(&SBUF(2), cmds, n * 8);
    return kssmRemote(wait, 0x9a16, n * 8 + 8);
}

int kesSndProcessBatch(int wait, u_int n, u_int *cmds)
{
    int ret;
    u_int i;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    if (n == 0)
        return 0;
    if (n >= 128)
        return -99;
    SBUF(0) = n;
    for (i = 1; i <= n; i++)
        SBUF(i) = *cmds++;
    return kssmRemote(wait, 0x9a17, (n + 1) * 4);
}

int kesSndLoadToMem(int wait, u_int flags, char *name, int a, int b, int c)
{
    int ret;
    u_int len;
    char *src, *dst;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(1) = a;
    SBUF(2) = b;
    SBUF(3) = c;
    SBUF(0) = flags;
    if (flags & 3) {
        src = name;
        dst = (char *)&SBUF(4);
        for (len = 0; len < 496; len++) {
            if ((*dst++ = *src++) == 0)
                break;
        }
        if (len >= 496)
            return -2;
    } else {
        SBUF(4) = (u_int)name;
        len = 4;
    }
    return kssmRemote(wait, 0x9a18, len + 17);
}

int kesSndLoadVoice(int wait, u_int flags, char *name, int a, int b, int c)
{
    int ret;
    u_int len;
    char *src, *dst;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(1) = a;
    SBUF(2) = b;
    SBUF(3) = c;
    SBUF(0) = flags;
    if (flags & 3) {
        src = name;
        dst = (char *)&SBUF(4);
        for (len = 0; len < 496; len++) {
            if ((*dst++ = *src++) == 0)
                break;
        }
        if (len >= 496)
            return -2;
    } else {
        SBUF(4) = (u_int)name;
        len = 4;
    }
    return kssmRemote(wait, 0x9a19, len + 17);
}

int kesSndSetCdRMode(int wait, u_char a, u_char b)
{
    int ret;

    if ((ret = kssmWaitRpcReady(wait)) != 0)
        return ret;
    SBUF(0) = a;
    SBUF(1) = b;
    return kssmRemote(wait, 0x9a1a, 8);
}
