/* devvif1.c (Sony EE SDK device library, VIF1), TU 219_devvif1.c.
 * Library build profile: --compiler-version 2.9-ee-990721 --small-data 8 with assembler
 * 2.9-ee-991111a (units with a short loop) or 2.10-ee-001003-1 (units whose original has a
 * volatile register access in a jal/branch delay slot); see include/215_libdma.h.
 * VIF1 registers are memory-mapped hardware, read/written through volatile pointers (eeregs.h). */
#ifndef DEVVIF1_219_H
#define DEVVIF1_219_H

typedef unsigned int u_int;
typedef unsigned short u_short;
typedef unsigned char u_char;
typedef unsigned int u_long128 __attribute__((mode(TI)));

#define VIF1_REG(off) (*(volatile u_int *)(0x10003c00 + (off)))
#define VIF1_STAT  VIF1_REG(0x000)
#define VIF1_FBRST VIF1_REG(0x010)
#define VIF1_ERR   VIF1_REG(0x020)
#define VIF1_MARK  VIF1_REG(0x030)
#define VIF1_CYCLE VIF1_REG(0x040)
#define VIF1_MODE  VIF1_REG(0x050)
#define VIF1_NUM   VIF1_REG(0x060)
#define VIF1_MASK  VIF1_REG(0x070)
#define VIF1_CODE  VIF1_REG(0x080)
#define VIF1_ITOPS VIF1_REG(0x090)
#define VIF1_BASE  VIF1_REG(0x0a0)
#define VIF1_OFST  VIF1_REG(0x0b0)
#define VIF1_TOPS  VIF1_REG(0x0c0)
#define VIF1_ITOP  VIF1_REG(0x0d0)
#define VIF1_TOP   VIF1_REG(0x0e0)
#define VIF1_R0    VIF1_REG(0x100)
#define VIF1_R1    VIF1_REG(0x110)
#define VIF1_R2    VIF1_REG(0x120)
#define VIF1_R3    VIF1_REG(0x130)
#define VIF1_C0    VIF1_REG(0x140)
#define VIF1_C1    VIF1_REG(0x150)
#define VIF1_C2    VIF1_REG(0x160)
#define VIF1_C3    VIF1_REG(0x170)
#define VIF1_FIFO  (*(volatile u_long128 *)0x10005000)

typedef struct {
	u_int row[4];
	u_int col[4];
	u_int mask;
	u_int code;
	u_int stat;
	u_short itop, itops, base, offset, top, tops;
	u_short mark, num;
	u_char error, cl, wl, cmod;
	u_char pad[4];
} sceDevVif1Cnd;

void sceDevVif1Reset(void);
int sceDevVif1Pause(int mode);
int sceDevVif1Continue(void);
u_int sceDevVif1PutErr(int interrupt, int miss1, int miss2);
u_int sceDevVif1GetErr(void);
int sceDevVif1Sync(void);
int sceDevVif1GetCnd(sceDevVif1Cnd *cnd);
int sceDevVif1PutFifo(u_long128 *addr, int n);
int sceDevVif1GetFifo(u_long128 *addr, int n);

#endif
