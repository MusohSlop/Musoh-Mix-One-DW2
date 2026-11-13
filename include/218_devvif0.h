/* devvif0.c (Sony EE SDK device library, VIF0), TU 218_devvif0.c.
 * Library build profile: --compiler-version 2.9-ee-990721 --small-data 8 with assembler
 * 2.9-ee-991111a (units with a short loop) or 2.10-ee-001003-1 (units whose original has a
 * volatile register access in a jal/branch delay slot); see include/215_libdma.h.
 * VIF0 registers are memory-mapped hardware, read/written through volatile pointers (eeregs.h). */
#ifndef DEVVIF0_218_H
#define DEVVIF0_218_H

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned char u_char;
typedef unsigned int u_long128 __attribute__((mode(TI)));

#define VIF0_REG(off) (*(volatile u_int *)(0x10003800 + (off)))
#define VIF0_STAT  VIF0_REG(0x000)
#define VIF0_FBRST VIF0_REG(0x010)
#define VIF0_ERR   VIF0_REG(0x020)
#define VIF0_MARK  VIF0_REG(0x030)
#define VIF0_CYCLE VIF0_REG(0x040)
#define VIF0_MODE  VIF0_REG(0x050)
#define VIF0_NUM   VIF0_REG(0x060)
#define VIF0_MASK  VIF0_REG(0x070)
#define VIF0_CODE  VIF0_REG(0x080)
#define VIF0_ITOPS VIF0_REG(0x090)
#define VIF0_ITOP  VIF0_REG(0x0d0)
#define VIF0_R0    VIF0_REG(0x100)
#define VIF0_R1    VIF0_REG(0x110)
#define VIF0_R2    VIF0_REG(0x120)
#define VIF0_R3    VIF0_REG(0x130)
#define VIF0_C0    VIF0_REG(0x140)
#define VIF0_C1    VIF0_REG(0x150)
#define VIF0_C2    VIF0_REG(0x160)
#define VIF0_C3    VIF0_REG(0x170)
#define VIF0_FIFO  (*(volatile u_long128 *)0x10004000)

typedef struct {
	u_int row[4];
	u_int col[4];
	u_int mask;
	u_int code;
	u_int stat;
	u_short itop, itops;
	u_short mark, num;
	u_char error, cl, wl, cmod;
	u_char pad[8];
} sceDevVif0Cnd;

void sceDevVif0Reset(void);
int sceDevVif0Pause(int mode);
int sceDevVif0Continue(void);
u_int sceDevVif0PutErr(int interrupt, int miss1, int miss2);
u_int sceDevVif0GetErr(void);
int sceDevVif0Sync(void);
int sceDevVif0GetCnd(sceDevVif0Cnd *cnd);
int sceDevVif0PutFifo(u_long128 *addr, int n);
int sceDevVif0GetFifo(u_long128 *addr, int n);

#endif
