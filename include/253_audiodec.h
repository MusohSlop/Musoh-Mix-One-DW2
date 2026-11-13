#ifndef DW2_253_AUDIODEC_H
#define DW2_253_AUDIODEC_H
/* Profile: cc 2.9-ee-990721, as 2.9-ee-991111a.
   audiodec.c: audio stream part of the Sony PS2 MPEG sample player (ezmovie), kpm-prefixed by Koei,
   with the IOP side replaced by koeiAdsHostTrans*. */
#define AU_STATE_INIT    0
#define AU_STATE_PRESET  1
#define AU_STATE_PLAY    2
#define AU_HDR_SIZE      40
typedef struct { unsigned int data; unsigned int addr; int size; int mode; } sceSifDmaData;
typedef struct {
    char id[4];          /* 0x04 */
    int size;            /* 0x08 */
    int type;            /* 0x0c */
    int rate;            /* 0x10 */
    int ch;              /* 0x14 */
    int interSize;       /* 0x18 */
    int loopStart;       /* 0x1c */
    int loopEnd;         /* 0x20 */
    int endFlag;         /* 0x24 */
    int reserved;        /* 0x28 */
} SpuStreamHeader;
typedef struct {
    int state;               /* 0x00 */
    SpuStreamHeader hdr;     /* 0x04 */
    int hdrCount;            /* 0x2c */
    unsigned char *data;     /* 0x30 */
    int put;                 /* 0x34 */
    int count;               /* 0x38 */
    int size;                /* 0x3c */
    int totalBytes;          /* 0x40 */
    int iopBuff;             /* 0x44 */
    int iopBuffSize;         /* 0x48 */
    int iopLastPos;          /* 0x4c */
    int totalBytesSent;      /* 0x50 */
} AudioDec;
extern void koeiAdsHostTransGetBufPos(int *);
extern void koeiAdsHostTransStop(void);
extern void koeiAdsHostTransStart(void);
extern void koeiAdsHostTransSetInfo(int, int);
extern void koeiAdsHostTransNotify(int);
extern int sendToIOP(int dst, unsigned char *src, int size);
extern void FlushCache(int);
extern unsigned int sceSifSetDma(sceSifDmaData *, int);
extern int sceSifDmaStat(unsigned int);

#endif
