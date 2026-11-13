#ifndef DW2_291_MPC_H
#define DW2_291_MPC_H
/* Shared declarations for Sony libmpeg mpc.c (TU 291): macroblock/picture layer decoding. */
#include "288_mpeg.h"

#define IPU_CMD   ((volatile u_int *)0x10002000)
#define IPU_CMD64 ((volatile long *)0x10002000)
#define IPU_CTRL  ((volatile u_int *)0x10002010)
#define IPU_BP    ((volatile u_int *)0x10002020)

extern int _isTop32dirty;
extern int _isDirty[10];
extern int _qscqsc, _intra_slice;

extern u_int _nextBit(int n);
extern u_int _peepBit(int n);
extern void _flushBuf(int n);
extern int _ipuVdec(int type);
extern int _extrainfo(void);
extern void _waitIpuIdle(void);

#endif
