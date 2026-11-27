#include "250_playmov.h"

#if DW2_REGION >= DW2_REGION_EU
#define PLAYMOV_DISP_HEIGHT 512    /* PAL screen */
#else
#define PLAYMOV_DISP_HEIGHT 448
#endif

typedef struct { unsigned int lsn; unsigned int size; char name[16]; unsigned char date[8]; } sceCdlFILE;
struct ThreadParam {
    int status;
    void (*entry)(void *);
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    unsigned int attr;
    unsigned int option;
    int waitType;
    int waitId;
    int wakeupCount;
};
extern int _gp;
extern int koeiAdsHostTransInit(int *);
extern void *memalign(unsigned int, unsigned int);
extern void *memset(void *, int, unsigned int);
extern void FlushCache(int);
extern void *sceSifAllocIopHeap(unsigned int);
extern int sceCdDiskReady(int);
extern int sceCdSearchFile(sceCdlFILE *, const char *);
extern int sceCdStInit(unsigned int, unsigned int, unsigned int);
extern int sceCdStStart(unsigned int, void *);
extern int sceGsSyncV(int);
extern void kpmDispCreate(void *, int, int, int, int);
extern void kpmDispClear(void *, int);
extern void kpmReadBufCreate(ReadBuf *);
extern void sceMpegInit(void);
extern int kpmVideoDecCreate(VideoDec *, unsigned char *, int, unsigned char *, unsigned char *, int, TimeStamp *, int);
extern int kpmAudioDecCreate(AudioDec *, unsigned char *, int, int);
extern int kpmVideoDecSetStream(VideoDec *, int, int, void *, void *);
extern void kpmVoBufCreate(VoBuf *, void *, void *, int);
extern int kpmVideoCallback();
extern int kpmAudioCallback();
extern void defMain(void);
extern void kpmVideoDecMain(void *);
extern int kpmVblankHandler(int);
extern int CreateThread(struct ThreadParam *);
extern int StartThread(int, void *);
extern int AddIntcHandler(int, int (*)(int), int);
extern int EnableIntc(int);

int initAll(int mode, int file, int size, unsigned char trycount, int (*abortFunc)(void), int dx, int dy)
{
    struct ThreadParam tp;
    sceCdlFILE fp;
    int hostSize;
    int ret;

    if (koeiAdsHostTransInit(&hostSize) != 0)
        return -1;
    pPlayMovWork = memalign(64, hostSize * 2 + sizeof(PlayMovWork));
    if (pPlayMovWork == 0)
        return -1;
    memset(pPlayMovWork, 0, sizeof(PlayMovWork));
    FlushCache(0);
    pPlayMovWork->thid1 = -1;
    pPlayMovWork->thid0 = -1;
    pPlayMovWork->vblankHid = -1;
    pPlayMovWork->iopBuf = sceSifAllocIopHeap(0x28010);
    if (pPlayMovWork->iopBuf == 0)
        return -1;
    iStrMode = 0;
    while (sceCdDiskReady(1) != 2) {
        if (abortFunc && (ret = abortFunc()) > 0)
            return ret;
    }
    if (size == 0) {
        while (!sceCdSearchFile(&fp, (const char *)file)) {
            if (abortFunc && (ret = abortFunc()) > 0)
                return ret;
        }
        file = fp.lsn;
        pPlayMovWork->strMode = fp.size;
    } else {
        pPlayMovWork->strMode = size;
    }
    while (!sceCdStInit(80, 5, ((unsigned int)pPlayMovWork->iopBuf + 15) & 0xfffffff0)) {
        if (abortFunc && (ret = abortFunc()) > 0)
            return ret;
    }
    pPlayMovWork->cdMode[0] = trycount;
    pPlayMovWork->cdMode[1] = 0;
    pPlayMovWork->cdMode[2] = 0;
    while (!sceCdStStart(file, pPlayMovWork->cdMode)) {
        if (abortFunc && (ret = abortFunc()) > 0)
            return ret;
    }
    pPlayMovWork->lsn = file;
    iStrMode = 2;
    sceGsSyncV(0);
    kpmDispCreate(pPlayMovWork->dbuff, 640, PLAYMOV_DISP_HEIGHT, dx, dy);
    if (!(mode & 1))
        kpmDispClear(pPlayMovWork->dbuff, 0);
    *(volatile unsigned int *)0x1000e000 |= 3;
    *(volatile unsigned int *)0x1000e010 = 4;
    kpmReadBufCreate(&pPlayMovWork->readBuf);
    sceMpegInit();
    kpmVideoDecCreate(&pPlayMovWork->videoDec, pPlayMovWork->mpegWork, PMW_MPEGWORK_SIZE, pPlayMovWork->viData,
                      pPlayMovWork->viTag, 256, pPlayMovWork->ts, 512);
    kpmAudioDecCreate(&pPlayMovWork->audioDec, pPlayMovWork->audioBuf, hostSize * 2, hostSize);
    kpmVideoDecSetStream(&pPlayMovWork->videoDec, 0, 0, kpmVideoCallback, &pPlayMovWork->readBuf);
    kpmVideoDecSetStream(&pPlayMovWork->videoDec, 3, 0, kpmAudioCallback, &pPlayMovWork->readBuf);
    kpmVoBufCreate(&pPlayMovWork->voBuf, (void *)(((unsigned int)pPlayMovWork->voData & 0x0fffffff) | 0x20000000),
                   pPlayMovWork->voTag, 1);
    tp.entry = (void (*)(void *))defMain;
    tp.stack = pPlayMovWork->defStack;
    tp.stackSize = 0x800;
    tp.initPriority = 0;
    tp.gpReg = &_gp;
    tp.option = 0;
    pPlayMovWork->thid0 = CreateThread(&tp);
    StartThread(pPlayMovWork->thid0, 0);
    tp.entry = kpmVideoDecMain;
    tp.stack = pPlayMovWork->vdStack;
    tp.stackSize = 0x5000;
    tp.gpReg = &_gp;
    tp.initPriority = 0;
    tp.option = 0;
    pPlayMovWork->thid1 = CreateThread(&tp);
    StartThread(pPlayMovWork->thid1, &pPlayMovWork->videoDec);
    pPlayMovWork->vblankHid = AddIntcHandler(2, kpmVblankHandler, 0);
    EnableIntc(2);
    pPlayMovWork->initDone = 1;
    return 0;
}
