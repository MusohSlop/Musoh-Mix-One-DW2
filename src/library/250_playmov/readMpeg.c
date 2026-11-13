#include "250_playmov.h"

extern int CheckAbort(void);
extern int kpmReadBufBeginPut(ReadBuf *, unsigned char **);
extern void kpmReadBufEndPut(ReadBuf *, int);
extern int kpmReadBufBeginGet(ReadBuf *, unsigned char **);
extern void kpmReadBufEndGet(ReadBuf *, int);
extern int sceCdStRead(unsigned int, unsigned int *, unsigned int, unsigned int *);
extern int sceCdStStart(unsigned int, void *);
extern int sceCdDiskReady(int);
extern int sceMpegDemuxPssRing(sceMpeg *, unsigned char *, int, unsigned char *, int);
extern int kpmAudioDecIsPreset(AudioDec *);
extern void kpmAudioDecStart(AudioDec *);
extern void kpmAudioDecReset(AudioDec *);
extern int kpmVoBufIsFull(VoBuf *);
extern void kpmStartDisplay(int);
extern void kpmEndDisplay(void);
extern void kpmDispClear(void *, int);
extern int sceGsSyncV(int);
extern int kpmVideoDecGetState(VideoDec *);
extern int kpmVideoDecFlush(VideoDec *);
extern int kpmVideoDecIsFlushed(VideoDec *);

int readMpeg(int mode, VideoDec *vd, ReadBuf *rb, int size)
{
    unsigned char *put_ptr;
    unsigned int err;
    unsigned char *get_ptr;
    int putsize, getsize, count, proceed;
    int readrest = size;
    int writerest = size;
    int isStarted = 0;
    int abort = 0;

    err = 0;
    while (writerest >= 5 && kpmVideoDecGetState(vd) != 3) {
        if (!abort) {
            abort = CheckAbort();
            if (abort)
                goto end;
        }
        putsize = kpmReadBufBeginPut(rb, &put_ptr);
        if (readrest > 0 && putsize >= 0x8000) {
            count = sceCdStRead(16, (unsigned int *)put_ptr, 1, &err);
            if (err) {
                while (!sceCdStStop())
                    ;
                while (sceCdDiskReady(1) != 2) {
                    abort = CheckAbort();
                    if (abort)
                        goto end;
                }
                while (!sceCdStStart(pPlayMovWork->lsn, pPlayMovWork->cdMode))
                    ;
                count = 0;
            }
            pPlayMovWork->lsn += count;
            count <<= 11;
            kpmReadBufEndPut(rb, count);
            readrest -= count;
        }
        kpmSwitchThread();
        getsize = kpmReadBufBeginGet(rb, &get_ptr);
        if (getsize > 0) {
            proceed = sceMpegDemuxPssRing(&vd->mpeg, get_ptr, getsize, rb->data, rb->size);
            kpmReadBufEndGet(rb, proceed);
            writerest -= proceed;
        }
        if (!isStarted && kpmAudioDecIsPreset(&pPlayMovWork->audioDec) && kpmVoBufIsFull(&pPlayMovWork->voBuf)) {
            kpmStartDisplay(1);
            isStarted = 1;
            kpmAudioDecStart(&pPlayMovWork->audioDec);
        }
    }
    while (!kpmVideoDecFlush(vd))
        kpmSwitchThread();
    while (!kpmVideoDecIsFlushed(vd) && kpmVideoDecGetState(vd) != 3)
        kpmSwitchThread();
end:
    kpmEndDisplay();
    kpmAudioDecReset(&pPlayMovWork->audioDec);
    if (!(mode & 2)) {
        sceGsSyncV(0);
        kpmDispClear(pPlayMovWork->dbuff, 0);
    }
    if (pPlayMovWork->error)
        err = -1;
    return abort ? abort : (err ? -1 : 0);
}
