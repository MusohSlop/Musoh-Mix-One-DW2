#ifndef DW2_367_TTY_H
#define DW2_367_TTY_H
/* tty.c (Sony EE libkernl DECI2 tty). Profile: -G0, cc 2.9-ee-990721, as 2.9-ee-991111a.
   wave 5 (LA2): TtyInfo.socket/wlen/rlen/wflag are volatile (route A/A2: tinfo is passed to sceDeci2Open as the
   sceTtyHandler callback argument; the handler writes wlen/rlen/wflag and reads socket). The original shows it:
   sceTtyInit re-reads socket right after storing it, sceTtyWrite reloads wlen as a full word and keeps the wflag
   test out of the likely slot. wbuf/rbuf/queue stay plain (volatile wbuf breaks sceTtyWrite, volatile queue sceTtyRead). */
typedef struct {
    int size;             /* 0x00 */
    volatile int count;   /* 0x04: filled by sceTtyHandler (DECI2 callback), busy-waited in sceTtyRead */
    unsigned char *rp;    /* 0x08 */
    unsigned char *wp;    /* 0x0c */
    unsigned char buf[256];
} Queue;
typedef struct {
    volatile int socket;  /* 0x00: read by sceTtyHandler (DECI2 event callback registered by sceDeci2Open) */
    volatile int wlen;    /* 0x04: read/written by sceTtyHandler (events 3/4) */
    volatile int rlen;    /* 0x08: written by sceTtyHandler (events 1/2) */
    volatile int wflag;   /* 0x0c: cleared by sceTtyHandler; busy-waited in sceTtyWrite */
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
