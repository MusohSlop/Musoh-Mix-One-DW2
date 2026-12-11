#include "291_mpc.h"

/* Whole-function asm (exact-asm, PROCESS.md 3): the original body is one hand-scheduled
   `.set noreorder` MMI block: 24 iterations of two 8x16-bit lines, src + add (paddh), clamped
   to [0, _maxval] (pminh/pmaxh) and packed to bytes (ppacb), with the store in the bnez delay
   slot; t0-t5 ($8-$13) are used as in the original, which no compiler allocation produces.
   _maxval is the local data label (0x00ff00ff x4) inside _copyRefImage's asm (0x312670).
   The trailing `jr $31; nop` is the compiler's return. Instruction text from the SLPM_620.05
   listing at 0x3125c8. */
void _copyAddRefImage(u_long128 *dst, u_long128 *src, u_long128 *add)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	li $12, 24\n\
	la $10, _maxval\n\
	lq $11, 0($10)\n\
1:	lq $8, 0($5)\n\
	addi $12, $12, -1\n\
	lq $13, 0($6)\n\
	addiu $4, $4, 16\n\
	lq $9, 16($5)\n\
	paddh $8, $8, $13\n\
	lq $2, 16($6)\n\
	pminh $8, $8, $11\n\
	paddh $9, $9, $2\n\
	pmaxh $8, $8, $0\n\
	pminh $9, $9, $11\n\
	addiu $5, $5, 32\n\
	pmaxh $9, $9, $0\n\
	addiu $6, $6, 32\n\
	ppacb $10, $9, $8\n\
	bnez $12, 1b\n\
	sq $10, -16($4)\n\
	.set reorder\n\
	" : : : "memory");
}
