/* ps2mem.h: the PS2 address windows the PC process maps at their PS2 addresses (port/src/ps2mem.c). */
#ifndef DW2_PS2MEM_H
#define DW2_PS2MEM_H

#define DW2_RAM_BASE 0x00100000u         /* first byte of emulated main RAM */
#define DW2_RAM_SIZE 0x02000000u         /* 32 MB */

#define DW2_REG32(address) (*(volatile unsigned int *)(address))
#define DW2_REG64(address) (*(volatile unsigned long long *)(address))

/* GS privileged registers the platform layer maintains. */
#define DW2_GS_CSR 0x12001000u

#endif
