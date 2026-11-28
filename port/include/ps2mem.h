/* ps2mem.h: the PS2 address windows the PC process maps at their PS2 addresses (port/src/ps2mem.c). */
#ifndef DW2_PS2MEM_H
#define DW2_PS2MEM_H

#define DW2_RAM_BASE 0x00100000u         /* first byte of emulated main RAM */
#define DW2_RAM_SIZE 0x02000000u         /* 32 MB */
/* The top of the PC layout of PS2 RAM: the heap from the end of the program's data up to DW2_HEAP_TOP, then the
   VU programs' .vutext (0x01f594f0 at the lowest, cdvd.c), the game thread's stack 0x01f80000..0x01fc0000
   (runtime.c), and .vudata (0x01fd4b00 at the lowest). The US PS2 heap is 27.1 MB; this one about 27.6 MB. */
#define DW2_HEAP_TOP 0x01f58000u

#define DW2_REG32(address) (*(volatile unsigned int *)(address))
#define DW2_REG64(address) (*(volatile unsigned long long *)(address))

/* GS privileged registers the platform layer maintains. */
#define DW2_GS_CSR 0x12001000u

#endif
