#ifndef DW2_257_VIBUF_H
#define DW2_257_VIBUF_H
/* vibuf.c: video input (IPU DMA) buffer of the Sony PS2 MPEG sample player (ezmovie), kpm-prefixed
   by Koei. Profile: cc 2.9-ee-990721, as 2.9-ee-991111a.
   Hardware registers are accessed through volatile pointers as in Sony eeregs.h (the DMAC/IPU are
   the asynchronous writers). */
typedef unsigned int u_int;
typedef unsigned long u_long;
typedef unsigned int u_long128 __attribute__((mode(TI)));
#define D3_CHCR  ((volatile u_int *)0x1000b000)
#define D3_MADR  ((volatile u_int *)0x1000b010)
#define D3_QWC   ((volatile u_int *)0x1000b020)
#define D4_CHCR  ((volatile u_int *)0x1000b400)
#define D4_MADR  ((volatile u_int *)0x1000b410)
#define D4_QWC   ((volatile u_int *)0x1000b420)
#define D4_TADR  ((volatile u_int *)0x1000b430)
#define IPU_CTRL ((volatile u_int *)0x10002010)
#define IPU_BP   ((volatile u_int *)0x10002020)
#define VIBUF_ELM_SIZE 2048
#define DmaAddr(val) (((u_int)(val)) & 0x0fffffff)
#define UncAddr(val) ((void *)(((u_int)(val) & 0x0fffffff) | 0x20000000))
typedef struct { long pts; long dts; int pos; int len; } TimeStamp;
typedef struct {
    u_int d4madr; u_int d4tadr; u_int d4qwc; u_int d4chcr;
    u_int d3madr; u_int d3qwc; u_int d3chcr; u_int ipubp; u_int ipuctrl;
} sceIpuDmaEnv;
typedef struct {
    u_long128 *data;      /* 0x00 */
    u_long128 *tag;       /* 0x04 */
    int n;                /* 0x08 */
    int dmaStart;         /* 0x0c */
    int dmaN;             /* 0x10 */
    int readBytes;        /* 0x14 */
    int buffSize;         /* 0x18 */
    sceIpuDmaEnv env;     /* 0x1c */
    int sema;             /* 0x40 */
    int isActive;         /* 0x44 */
    long totalBytes;      /* 0x48 */
    TimeStamp *ts;        /* 0x50 */
    int n_ts;             /* 0x54 */
    int count_ts;         /* 0x58 */
    int wt_ts;            /* 0x5c */
} ViBuf;
struct SemaParam { int currentCount; int maxCount; int initCount; int numWaitThreads; u_int attr; u_int option; };
extern int CreateSema(struct SemaParam *);
extern int DeleteSema(int);
extern int WaitSema(int);
extern int SignalSema(int);
extern void setD3_CHCR(u_int);
extern void setD4_CHCR(u_int);
extern void scTag2(u_long128 *q, void *addr, u_int id, u_int qwc);
extern int kpmViBufReset(ViBuf *);

#endif
