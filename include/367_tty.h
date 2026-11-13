#ifndef DW2_367_TTY_H
#define DW2_367_TTY_H
/* tty.c (Sony EE libkernl DECI2 tty). Profile: -G0, cc 2.9-ee-990721, as 2.9-ee-991111a. */
typedef struct {
    int size;             /* 0x00 */
    volatile int count;   /* 0x04: filled by sceTtyHandler (DECI2 callback), busy-waited in sceTtyRead */
    unsigned char *rp;    /* 0x08 */
    unsigned char *wp;    /* 0x0c */
    unsigned char buf[256];
} Queue;
typedef struct {
    int socket;           /* 0x00 */
    int wlen;             /* 0x04 */
    int rlen;             /* 0x08 */
    int wflag;            /* 0x0c */
    unsigned char *wbuf;  /* 0x10 */
    unsigned char *rbuf;  /* 0x14 */
    Queue *queue;         /* 0x18 */
} TtyInfo;
typedef struct { unsigned short len; unsigned short rsvd; unsigned short proto; char src; char dst; } sceDeci2Hdr;
typedef struct { sceDeci2Hdr deci2; int ttyp; } TtyHdr;

extern TtyInfo tinfo;
extern unsigned char wbuf[];
extern unsigned char rbuf[];
extern int kprintf(const char *, ...);
extern int FlushCache(int);
extern int sceDeci2Open(unsigned short, void *, void (*)(int, int, TtyInfo *));
extern int sceDeci2ExRecv(int, void *, unsigned short);
extern int sceDeci2ExSend(int, void *, unsigned short);
extern int sceDeci2ReqSend(int, char);
extern void sceDeci2Poll(int);
extern Queue *QueueInit(int);
extern void QueuePeekWriteDone(Queue *);
extern void QueuePeekReadDone(Queue *);
extern void sceTtyHandler(int, int, TtyInfo *);
#define TTY_UNCACHED(p) ((void *)((unsigned int)(p) | 0x20000000))

#endif
