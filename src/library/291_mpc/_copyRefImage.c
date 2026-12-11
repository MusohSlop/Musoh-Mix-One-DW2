#include "291_mpc.h"

/* Whole-function asm (exact-asm, PROCESS.md 3): the original body is one hand-scheduled
   `.set noreorder` MMI block: 24 iterations of two 8x16-bit lines clamped to [0, _maxval]
   (pminh/pmaxh) and packed to bytes (ppacb), store in the bnez delay slot, t0-t4 ($8-$12).
   The block also holds the routine's constant _maxval (0x00ff00ff x4, a local label, also used
   by _copyAddRefImage) after the loop, on a 16-byte boundary; the original's two alignment
   NOPs before it are written out because this unit's object starts the function at a different
   offset modulo 16 than the original mpc.o did. The data words are the original hand-written
   asm's own (PROCESS.md 3: data words inside exact-asm). The trailing `jr $31; nop` is the
   compiler's return. Instruction text from the SLPM_620.05 listing at 0x312628. */
void _copyRefImage(u_long128 *dst, u_long128 *src)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	li $12, 24\n\
	la $10, _maxval\n\
	lq $11, 0($10)\n\
1:	lq $8, 0($5)\n\
	addi $12, $12, -1\n\
	pminh $8, $8, $11\n\
	lq $9, 16($5)\n\
	pmaxh $8, $8, $0\n\
	pminh $9, $9, $11\n\
	addiu $5, $5, 32\n\
	pmaxh $9, $9, $0\n\
	addiu $4, $4, 16\n\
	ppacb $10, $9, $8\n\
	bnez $12, 1b\n\
	sq $10, -16($4)\n\
	nop\n\
	nop\n\
_maxval:\n\
	.word 0x00ff00ff\n\
	.word 0x00ff00ff\n\
	.word 0x00ff00ff\n\
	.word 0x00ff00ff\n\
	.set reorder\n\
	" : : : "memory");
}
