#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0TransMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FVECTOR tv)
{
	__asm__ __volatile__("\n\
	lqc2 vf4, 0($6)\n\
	lqc2 vf5, 48($5)\n\
	lq $7, 0($5)\n\
	lq $8, 16($5)\n\
	lq $9, 32($5)\n\
	vadd.xyz vf5, vf5, vf4\n\
	sq $7, 0($4)\n\
	sq $8, 16($4)\n\
	sq $9, 32($4)\n\
	sqc2 vf5, 48($4)\n\
	" : : : "memory");
}
