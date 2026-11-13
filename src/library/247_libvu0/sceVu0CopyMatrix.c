#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0CopyMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1)
{
	__asm__ __volatile__("\n\
	lq $6, 0($5)\n\
	lq $7, 16($5)\n\
	lq $8, 32($5)\n\
	lq $9, 48($5)\n\
	sq $6, 0($4)\n\
	sq $7, 16($4)\n\
	sq $8, 32($4)\n\
	sq $9, 48($4)\n\
	" : : : "memory");
}
