#ifndef DW2_288_MPEG_H
#define DW2_288_MPEG_H
/* Shared declarations for Sony libmpeg mpeg.c (TU 288, "PsIIlibmpeg 1510"). */

typedef unsigned char u_char;
typedef unsigned int u_int;
typedef unsigned long u_long;   /* 64-bit on the EE */
typedef int u_long128 __attribute__((mode(TI)));

typedef struct {
    int width;          /* 0x00 */
    int height;         /* 0x04 */
    int frameCount;     /* 0x08 */
    long pts;           /* 0x10 */
    long dts;           /* 0x18 */
    u_long flags;       /* 0x20 */
    long pts2nd;        /* 0x28 */
    long dts2nd;        /* 0x30 */
    u_long flags2nd;    /* 0x38 */
    struct _sceMpegSys *sys; /* 0x40 */
} sceMpeg;

typedef struct {
    int type;
    long pts;
    long dts;
} sceMpegCbDataTimeStamp;

typedef struct {
    int type;
    u_char *header;
    u_char *data;
    u_int len;
    long pts;
    long dts;
} sceMpegCbDataStr;

typedef union {
    int type;
    sceMpegCbDataTimeStamp ts;
    sceMpegCbDataStr str;
} sceMpegCbData;

typedef int (*sceMpegCallback)(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);

typedef struct {
    sceMpegCallback func;
    void *data;
} _MpegCbEntry;

/* simple linear allocator, 16 bytes */
typedef struct {
    u_char *top;        /* 0x00 */
    int size;           /* 0x04 */
    u_char *cur;        /* 0x08 */
    u_char *dyn;        /* 0x0c */
} _alalc;

typedef struct _sceMpegSys {
    int isEnd;          /* 0x00 */
    int nDecoded;       /* 0x04 */
    int isStarted;      /* 0x08 */
    _MpegCbEntry cb[7]; /* 0x0c */
    void *wbuf;         /* 0x44 */
    int i48;            /* 0x48 */
    u_int dmaEnv[9];    /* 0x4c sceIpuDmaEnv */
    int isPtsGap;       /* 0x70 */
    int pad74;
    long ptsGap;        /* 0x78 */
    int i80;            /* 0x80 */
    int pad84;
    long l88;           /* 0x88 */
    int i90;            /* 0x90 */
    int decodeModeI;    /* 0x94 */
    int decodeModeP;    /* 0x98 */
    int decodeModeB;    /* 0x9c */
    int countI;         /* 0xa0 */
    int countP;         /* 0xa4 */
    int countB;         /* 0xa8 */
    int iac;            /* 0xac */
    int ib0;            /* 0xb0 */
    int centerOff[2];   /* 0xb4 */
    int ibc;            /* 0xbc */
    int ic0;            /* 0xc0 */
    int ic4;            /* 0xc4 */
    int ic8;            /* 0xc8 */
    int dispWidth;      /* 0xcc */
    int dispHeight;     /* 0xd0 */
    int structure;      /* 0xd4 */
    u_long128 *imageBuff; /* 0xd8 */
    int idc;            /* 0xdc */
    int ie0;            /* 0xe0 */
    int ie4;            /* 0xe4 */
    int brokenLink;     /* 0xe8 */
    int padec;
    long ptm;           /* 0xf0 */
    int isPtm;          /* 0xf8 */
    u_char *refBuf[3];  /* 0xfc */
    _alalc alalc;       /* 0x108 */
} _sceMpegSys;          /* 0x118 */

extern sceMpeg *_theSceMpeg;
extern u_long128 *_bsDatap;
extern int _bsDataSize;
extern int _totalFrames;
extern int _picture_structure;
extern int _isSecondField;
extern int _isOutputPicture;

typedef struct _RefImage _RefImage;
struct _RefImage {
    u_long128 *buf;     /* 0x00 */
    int width;          /* 0x04 */
    int height;         /* 0x08 */
    int mbw;            /* 0x0c */
    int mbh;            /* 0x10 */
    int pad14;
    long pts;           /* 0x18 */
    long dts;           /* 0x20 */
    int isValid;        /* 0x28 */
    int flag[6];        /* 0x2c packed into sceMpeg.flags: bits 0, 3, 8, 7, 6, 5 */
    int disp[6];        /* 0x44 copied to sys->centerOff[0..1], ibc, ic0, ic4, ic8 */
    int dispWidth;      /* 0x5c */
    int dispHeight;     /* 0x60 */
    int pad64;
};                      /* 0x68 */
extern _RefImage _refFrame0, _refFrame1, _refFrame2;
extern _RefImage _refTop0, _refTop1, _refTop2;
extern _RefImage _refBot0, _refBot1, _refBot2;
extern _RefImage *_forwFrame, *_backFrame, *_zFrame;
extern _RefImage *_forwTop, *_backTop, *_zTop;
extern _RefImage *_forwBot, *_backBot, *_zBot;

extern int _sendDataToIPU(u_long128 *p, int size);
extern void sceIpuInit(void);
extern void _initSeqAgain(void);
extern void _clearEach(void);
extern void _clearOnce(void);
extern int _getpic(sceMpeg *mp);
extern int sceMpegReset(sceMpeg *mp);
extern int sceMpegClearRefBuff(sceMpeg *mp);
extern int _decodeOrSkip(sceMpeg *mp, int count, int mode);
extern int _sceMpegFlush(sceMpeg *mp);
extern u_char *_alalcAlloc(_alalc *a, int size, int align);
extern void _alalcInit(_alalc *a, u_char *top, int size);
extern void _alalcSetDynamic(_alalc *a);
extern int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata);
extern void _Error(char *msg);
extern void _Error1(const char *fmt, int arg);
extern void _lastFrame(int n);
extern int _nextHeader(void);
extern int _decodeOrSkipFrame(sceMpeg *mp, int count, int mode);
extern int _decodeOrSkipField(sceMpeg *mp, int count, int mode);
extern int _updateRefImage(int flag);
extern int _decPicture(int frame, int n);
extern void _outputFrame(int frame, int n);
extern int _defStopDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);
extern int _defRestartDMA(sceMpeg *mp, sceMpegCbData *cbdata, void *anyData);

/* (moved from 291_mpc.h: _mbcont is also written by init.c _clearOnce) */
/* motion-compensation kernel argument (the _rix_* / _ri0_* MMI routines), 28 bytes */
typedef struct {
    u_long128 *dst;     /* 0x00 */
    int shift;          /* 0x04 byte alignment for qfsrv */
    int count;          /* 0x08 */
    int flags;          /* 0x0c */
    int stride;         /* 0x10 */
    u_char *src0;       /* 0x14 */
    u_char *src1;       /* 0x18 */
} _MCArg;
typedef void (*_MCFunc)(_MCArg *a);

/* macroblock work area: two 320-byte entries (double-buffered) and the current index */
typedef struct {
    u_char *buf;        /* 0x000 */
    u_long128 *dct;     /* 0x004 IPU DMA source */
    u_int ref0[4];      /* 0x008 to-SPR DMA source addresses of the reference blocks */
    u_int ref1[4];      /* 0x018 */
    _MCFunc mc0[4];     /* 0x028 */
    _MCFunc mc1[4];     /* 0x038 */
    _MCArg arg0[4];     /* 0x048 */
    _MCArg arg1[4];     /* 0x0b8 */
    u_long128 *dst;     /* 0x128 */
    int nmc;            /* 0x12c */
    int intra;          /* 0x130 */
    int skipFwd;        /* 0x134 set by _motionComp0 (MBAinc == 1 && motion_forward) */
    int hasMC;          /* 0x138 */
    int isSkipped;      /* 0x13c */
} _MbContEntry;         /* 0x140 */
typedef struct {
    _MbContEntry e[2];  /* 0x000 */
    int cur;            /* 0x280 */
    int last;           /* 0x284 */
} _MbCont;
extern _MbCont _mbcont;

#endif
