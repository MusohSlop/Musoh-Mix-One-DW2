#include "247_libvu0.h"

/* Whole-function asm (exact-asm): hand-written VU0 block (own labels, j, li.s literal in .lit4);
   instruction text from the SLPM_620.05 listing. */
void sceVu0RotMatrixY(sceVu0FMATRIX m0, sceVu0FMATRIX m1, float ry)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	mtc1 $0, $f0\n\
	c.lt.s $f12, $f0\n\
	li.s $f0, 1.57079637050628662109e0\n\
	bc1f 1f\n\
	nop\n\
	add.s $f12, $f0, $f12\n\
	j 2f\n\
	li $7, 1\n\
1:\n\
	sub.s $f12, $f0, $f12\n\
	move $7, $0\n\
2:\n\
	mfc1 $8, $f12\n\
	qmtc2 $8, vf6\n\
	move $6, $31\n\
	jal _sceVu0ecossin\n\
	nop\n\
	move $31, $6\n\
	vmove.xyzw vf6, vf5\n\
	vmove.xyzw vf7, vf5\n\
	vmove.xyzw vf8, vf5\n\
	vmove.xyzw vf9, vf5\n\
	vaddw.y vf7, vf5, vf0\n\
	vaddw.w vf9, vf5, vf0\n\
	vsub.zw vf4, vf4, vf4\n\
	vsubx.z vf6, vf5, vf4\n\
	vaddy.x vf6, vf5, vf4\n\
	vaddx.x vf8, vf5, vf4\n\
	vaddy.z vf8, vf5, vf4\n\
	li $7, 4\n\
3:\n\
	lqc2 vf4, 0($5)\n\
	vmulax.xyzw ACC, vf6, vf4\n\
	vmadday.xyzw ACC, vf7, vf4\n\
	vmaddaz.xyzw ACC, vf8, vf4\n\
	vmaddw.xyzw vf5, vf9, vf4\n\
	sqc2 vf5, 0($4)\n\
	addi $7, $7, -1\n\
	addi $5, $5, 16\n\
	bne $0, $7, 3b\n\
	addi $4, $4, 16\n\
	.set reorder\n\
	" : : : "memory");
}
