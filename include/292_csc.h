#ifndef DW2_292_CSC_H
#define DW2_292_CSC_H
/* Shared declarations for Sony libmpeg csc.c (TU 292): IPU colour-space conversion. */
#include "288_mpeg.h"

/* count is written by the DMA channel 3 handler _ch3dmaCSC and busy-waited by _doCSC2 with no store or
   call in the loop (PROCESS.md: struct field route B), so it is volatile. _ch3dmaCSC's original has the
   volatile count store in its jr delay slot, which the 2.10-ee-001003-1 assembler reproduces. */
typedef struct {
    volatile int count; /* 0x00 */
    u_int madr;         /* 0x04 */
    u_int qwc;          /* 0x08 */
    u_int mbs;          /* 0x0c */
} _CscDma;
extern _CscDma _cscDma;
extern int isCSCerror;

#define IPU_CMD   ((volatile u_int *)0x10002000)
#define IPU_CTRL  ((volatile u_int *)0x10002010)
#define D3_CHCR   ((volatile u_int *)0x1000b000)
#define D3_MADR   ((volatile u_int *)0x1000b010)
#define D3_QWC    ((volatile u_int *)0x1000b020)
#define D4_CHCR   ((volatile u_int *)0x1000b400)
#define D4_MADR   ((volatile u_int *)0x1000b410)
#define D4_QWC    ((volatile u_int *)0x1000b420)
#define D_STAT    ((volatile u_int *)0x1000e010)

extern void _sendIpuCommand(u_int cmd);
extern int AddDmacHandler(int ch, int (*handler)(int), int next);
extern int RemoveDmacHandler(int ch, int id);
extern int EnableDmac(int ch);
extern int DisableDmac(int ch);
extern void _doCSC(u_long128 *buf, int mbs);
extern void _doCSC2(u_long128 *buf, int mbs);
extern int _ch3dmaCSC(int ch);
extern void _csc_storeRefImage(_RefImage *ref);

#endif
