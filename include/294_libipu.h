#ifndef DW2_294_LIBIPU_H
#define DW2_294_LIBIPU_H
/* Shared declarations for Sony libipu (libipu.c TU 294, ipuinit.c TU 295, "PsIIlibipu  15"). */

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef int u_long128 __attribute__((mode(TI)));

typedef struct {
    u_int d4madr;   /* 0x00 */
    u_int d4tadr;   /* 0x04 */
    u_int d4qwc;    /* 0x08 */
    u_int d4chcr;   /* 0x0c */
    u_int d3madr;   /* 0x10 */
    u_int d3qwc;    /* 0x14 */
    u_int d3chcr;   /* 0x18 */
    u_int ipubp;    /* 0x1c */
    u_int ipuctrl;  /* 0x20 */
} sceIpuDmaEnv;

/* EE hardware registers (eeregs.h) */
#define IPU_CMD   ((volatile u_int *)0x10002000)
#define IPU_CTRL  ((volatile u_int *)0x10002010)
#define IPU_BP    ((volatile u_int *)0x10002020)
#define IPU_TOP   ((volatile u_int *)0x10002030)
#define IPU_in_FIFO ((volatile u_long128 *)0x10007010)
#define D3_CHCR   ((volatile u_int *)0x1000b000)
#define D3_MADR   ((volatile u_int *)0x1000b010)
#define D3_QWC    ((volatile u_int *)0x1000b020)
#define D4_CHCR   ((volatile u_int *)0x1000b400)
#define D4_MADR   ((volatile u_int *)0x1000b410)
#define D4_QWC    ((volatile u_int *)0x1000b420)
#define D4_TADR   ((volatile u_int *)0x1000b430)

extern void sceIpuStopDMA(sceIpuDmaEnv *env);
extern void sceIpuRestartDMA(sceIpuDmaEnv *env);
extern int sceIpuSync(int mode, u_short timeout);
extern void sceIpuInit(void);

#endif
