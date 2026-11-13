#ifndef DW2_006_CDLIB_H
#define DW2_006_CDLIB_H
/* cdlib.c: CD sector reads and the queued "sector read list" stepped from wait_vsync. */

typedef struct SecReadList {
    int sector;         /* absolute sector (file base already added) */
    int count;          /* sectors */
    void **buffer;      /* receives the pMemAlign'd buffer */
    int state;          /* 0 lock BGM, 1 issue read, 2 wait BGM, 3 sync, 4 done, 5 skip */
} SecReadList;

typedef struct CdRMode {
    unsigned char trycount, spindlctrl, datapattern, pad;
} CdRMode;

extern int gDataSector[2];
extern CdRMode gCdRMode;
extern SecReadList gSecReadList[256];
extern volatile int gSecReadListCnt;
extern volatile int gSecReadListNow;
extern volatile int gLockTime;
extern int g_bSoftReset;
extern unsigned long pad_tr;

extern void *pMemAlign(int align, int size);
extern void free(void *);
extern void wait_vsync(void);
extern void SyncVSync(void);
extern void kSndWrapFlush(int);
extern int kSndWrapBGMstatus(void);
extern void kSndWrapBGMlock(void);
extern void kSndWrapBGMunlock(void);
extern int sceCdRead(unsigned int lsn, unsigned int sectors, void *buf, CdRMode *mode);
extern int sceCdSync(int mode);
extern int sceCdGetError(void);
extern int sceCdBreak(void);

void StopSectorReadList(void);

#endif
