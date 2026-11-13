#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0RotTransPersN(sceVu0IVECTOR *v0, sceVu0FMATRIX m0, sceVu0FVECTOR *v1, int n, int mode)
{
	__asm__ __volatile__("\n\
	lqc2 vf4, 0($5)\n\
	lqc2 vf5, 16($5)\n\
	lqc2 vf6, 32($5)\n\
	lqc2 vf7, 48($5)\n\
1:\n\
	lqc2 vf8, 0($6)\n\
	vmulax.xyzw ACC, vf4, vf8\n\
	vmadday.xyzw ACC, vf5, vf8\n\
	vmaddaz.xyzw ACC, vf6, vf8\n\
	vmaddw.xyzw vf9, vf7, vf8\n\
	vdiv Q, vf0w, vf9w\n\
	vwaitq\n\
	vmulq.xyz vf9, vf9, Q\n\
	vftoi4.xyzw vf10, vf9\n\
	beqz $8, 2f\n\
	vftoi0.zw vf10, vf9\n\
2:\n\
	sqc2 vf10, 0($4)\n\
	addi $7, $7, -1\n\
	addi $6, $6, 16\n\
	addi $4, $4, 16\n\
	bne $0, $7, 1b\n\
	" : : : "memory");
}
