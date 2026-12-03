#ifndef DW2_254_VIDEODEC_H
#define DW2_254_VIDEODEC_H
/* videodec.c: video decoder part of the Sony PS2 MPEG sample player (ezmovie), kpm-prefixed by Koei.
   Profile: -G8 (pPlayMovWork is gp-relative), cc 2.9-ee-990721, as 2.9-ee-991111a. */
typedef struct { long pts; long dts; int pos; int len; } TimeStamp;
typedef struct {
    int width;          /* 0x00 */
    int height;         /* 0x04 */
    int frameCount;     /* 0x08 */
    long pts;           /* 0x10 */
    long dts;           /* 0x18 */
    unsigned long flags;/* 0x20 */
    long pts2nd;
    long dts2nd;
    unsigned long flags2nd;
    void *sys;          /* 0x40 */
} sceMpeg;
typedef struct { unsigned char pad[0x60]; } ViBuf;
typedef struct {
    sceMpeg mpeg;       /* 0x00 */
    ViBuf vibuf;        /* 0x48 */
    int state;          /* 0xa8 */
} VideoDec;
typedef struct { void *data; void *tag; volatile int write; volatile int count; int size; } VoBuf; /* write/count volatile: busy-waited (PROCESS.md VoBuf ruling) */
typedef struct { unsigned char pad[0x54]; } AudioDec;
#include "252_readbuf.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
/* Europe: 640x512 output frame; voTag and the sceMpeg work area grow with it, so every field from readBuf on
   is 0x32000 further (EU initAll: viTag 0x17c240, mpegWork 0x17d280 size 0x168800, readBuf 0x2e5a80,
   videoDec 0x376618, audioDec 0x3766d0). */
#define PMW_VODATA_SIZE 0x140000
#define PMW_VITAG 0x17c240
#define PMW_MPEGWORK_SIZE 0x168800
#else
#define PMW_VODATA_SIZE 0x12c000
#define PMW_VITAG 0x160a40
#define PMW_MPEGWORK_SIZE 0x152000
#endif
typedef struct {
    unsigned char voData[PMW_VODATA_SIZE]; /* 0x000000 video output frame (used uncached) */
    unsigned char voTag[PMW_VITAG - PMW_VODATA_SIZE]; /* 0x12c000 */
    unsigned char viTag[0x161a80 - 0x160a40]; /* 0x160a40 video input DMA tags */
    unsigned char mpegWork[PMW_MPEGWORK_SIZE]; /* 0x161a80 sceMpeg work area */
    ReadBuf readBuf;                /* 0x2b3a80 */
    unsigned char pad0b[0x2bbac0 - 0x2b3a80 - sizeof(ReadBuf)];
    unsigned char viData[0x80000];  /* 0x2bbac0 video input buffer */
    unsigned char defStack[0x800];  /* 0x33bac0 defMain thread stack */
    unsigned char vdStack[0x5000];  /* 0x33c2c0 kpmVideoDecMain thread stack */
    unsigned char dbuff[0x330];     /* 0x3412c0: sceGsDBuffDc display double buffer (kpmDispSwitch) */
    unsigned char pad0c[0x341600 - 0x3412c0 - 0x330];
    TimeStamp ts[0x200];            /* 0x341600 */
    VoBuf voBuf;                    /* 0x344600 */
    int pad1;
    VideoDec videoDec;              /* 0x344618 */
    int pad2;
    int vblankHid;                  /* 0x3446cc */
    AudioDec audioDec;              /* 0x3446d0 */
    int strMode;                    /* 0x344724 */
    int thid0;                      /* 0x344728 */
    int thid1;                      /* 0x34472c */
    void *iopBuf;                   /* 0x344730 */
    int (*abortFunc)(void);         /* 0x344734 */
    int abortArg;                   /* 0x344738 */
    unsigned char cdMode[4];        /* 0x34473c sceCdRMode for sceCdStStart */
    int initDone;                   /* 0x344740 */
    int lsn;                        /* 0x344744 stream position in sectors */
    int error;                      /* 0x344748 nonzero: report a read error from readMpeg */
    unsigned char audioBuf[0] __attribute__((aligned(64))); /* 0x344780 IOP transfer buffer (memalign'd tail) */
} PlayMovWork;
typedef int (*sceMpegCallback)(sceMpeg *, void *, void *);
typedef struct { int type; long pts; long dts; } sceMpegCbDataTimeStamp;

extern PlayMovWork *pPlayMovWork;
extern int sceMpegCreate(sceMpeg *, unsigned char *, int);
extern int sceMpegDelete(sceMpeg *);
extern int sceMpegAddCallback(sceMpeg *, int, sceMpegCallback, void *);
extern int sceMpegAddStrCallback(sceMpeg *, int, int, void *, void *);
extern void sceMpegSetDecodeMode(sceMpeg *, int, int);
extern int sceMpegIsRefBuffEmpty(sceMpeg *);
extern void kpmViBufCreate(ViBuf *, void *, void *, int, TimeStamp *, int);
extern void kpmViBufDelete(ViBuf *);
extern int kpmViBufReset(ViBuf *);
extern int kpmViBufBeginPut(ViBuf *, unsigned char **, int *, unsigned char **, int *);
extern int kpmViBufEndPut(ViBuf *, int);
extern int kpmViBufPutTs(ViBuf *, TimeStamp *);
extern int kpmViBufGetTs(ViBuf *, TimeStamp *);
extern int kpmViBufCount(ViBuf *);
extern void kpmViBufFlush(ViBuf *);
extern void kpmViBufAddDMA(ViBuf *);
extern void kpmViBufStopDMA(ViBuf *);
extern void kpmViBufRestartDMA(ViBuf *);
extern void kpmVoBufReset(VoBuf *);
extern int kpmAudioDecSendToIOP(AudioDec *);
extern void kpmSwitchThread(void);
extern int kpmVideoDecReset(VideoDec *);
extern int kpmVideoDecAbort(VideoDec *);
extern int kpmVideoDecSetState(VideoDec *, int);
extern void kpmVideoDecBeginPut(VideoDec *, unsigned char **, int *, unsigned char **, int *);
extern void kpmVideoDecEndPut(VideoDec *, int);
extern int kpmVideoDecInputCount(VideoDec *);
extern int decBs0(VideoDec *);
extern void proceedAudio(void);
extern int cpy2area(unsigned char *pd0, int d0, unsigned char *pd1, int d1, unsigned char *ps0, int s0, unsigned char *ps1, int s1);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memcpy(void *, const void *, __SIZE_TYPE__);
#else
extern void *memcpy(void *, const void *, unsigned int);
#endif
extern int mpegError(sceMpeg *, void *, void *);
extern int mpegNodata(sceMpeg *, void *, void *);
extern int mpegStopDMA(sceMpeg *, void *, void *);
extern int mpegRestartDMA(sceMpeg *, void *, void *);
extern int mpegBackground(sceMpeg *, void *, void *);
extern int mpegTS(sceMpeg *, sceMpegCbDataTimeStamp *, void *);

#endif
