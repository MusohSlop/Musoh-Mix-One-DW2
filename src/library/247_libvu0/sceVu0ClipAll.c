#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
int sceVu0ClipAll(sceVu0FVECTOR minv, sceVu0FVECTOR maxv, sceVu0FMATRIX ms, sceVu0FVECTOR *vm, int n)
{
	__asm__ __volatile__("\n\
	lqc2 vf8, 0($7)\n\
	lqc2 vf4, 0($6)\n\
	lqc2 vf5, 16($6)\n\
	lqc2 vf6, 32($6)\n\
	lqc2 vf7, 48($6)\n\
	lqc2 vf9, 0($4)\n\
	lqc2 vf10, 0($5)\n\
	lqc2 vf11, 0($4)\n\
	lqc2 vf12, 0($5)\n\
1:\n\
	vmulax.xyzw ACC, vf4, vf8\n\
	vmadday.xyzw ACC, vf5, vf8\n\
	vmaddaz.xyzw ACC, vf6, vf8\n\
	vmaddw.xyzw vf8, vf7, vf8\n\
	vmulw.xyz vf11, vf9, vf8\n\
	vmulw.xyz vf12, vf10, vf8\n\
	vnop\n\
	vnop\n\
	ctc2 $0, $16\n\
	vsub.xyw vf11, vf8, vf11\n\
	vsub.xyw vf12, vf12, vf8\n\
	vmove.w vf11, vf9\n\
	vmove.w vf12, vf10\n\
	vnop\n\
	addi $7, $7, 16\n\
	lqc2 vf8, 0($7)\n\
	addi $8, $8, -1\n\
	cfc2 $2, $16\n\
	andi $2, $2, 0xc0\n\
	beqz $2, 2f\n\
	bne $0, $8, 1b\n\
	addi $2, $0, 1\n\
2:\n\
	" : : : "memory");
}
