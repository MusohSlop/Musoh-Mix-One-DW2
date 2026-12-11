#include "369_sifcmd.h"

/* Whole-function asm (exact-asm, PROCESS.md 3): the original body is one hand-scheduled
   `.set noreorder` block (Sony's data-cache write-back loop, CACHE 0x18 = DHWBIN on 64-byte
   lines with SYNC around every CACHE, an 8x unrolled main loop and a remainder loop with the
   R5900 short-loop NOP) using t9 and t0-t3 ($8-$11), which the compiler never picks first.
   The block returns by itself with `jr $31; nop` and never restores `.set reorder`, so the
   compiler's own `j $31` that follows is assembled without a delay-slot NOP; it is the last
   word of the function (its delay slot is the first word of the next object, sceSifInitRpc).
   Instruction text from the SLPM_620.05 listing at 0x326f78. */
void sceSifWriteBackDCache(void *ptr, int size)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	lui $25, 0xffff\n\
	ori $25, $25, 0xffc0\n\
	blez $5, 9f\n\
	addu $10, $4, $5\n\
	and $8, $4, $25\n\
	addiu $10, $10, -1\n\
	and $9, $10, $25\n\
	subu $10, $9, $8\n\
	srl $11, $10, 6\n\
	addiu $11, $11, 1\n\
	andi $9, $11, 7\n\
	beqz $9, 2f\n\
	srl $10, $11, 3\n\
1:	sync\n\
	cache 0x18, 0($8)\n\
	sync\n\
	addiu $9, $9, -1\n\
	nop\n\
	bgtz $9, 1b\n\
	addiu $8, $8, 64\n\
2:	beqz $10, 9f\n\
3:	addiu $10, $10, -1\n\
	sync\n\
	cache 0x18, 0($8)\n\
	sync\n\
	cache 0x18, 64($8)\n\
	sync\n\
	cache 0x18, 128($8)\n\
	sync\n\
	cache 0x18, 192($8)\n\
	sync\n\
	cache 0x18, 256($8)\n\
	sync\n\
	cache 0x18, 320($8)\n\
	sync\n\
	cache 0x18, 384($8)\n\
	sync\n\
	cache 0x18, 448($8)\n\
	sync\n\
	bgtz $10, 3b\n\
	addiu $8, $8, 512\n\
9:	jr $31\n\
	nop\n\
	");
}
