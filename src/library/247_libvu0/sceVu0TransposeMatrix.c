#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0TransposeMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1)
{
	__asm__ __volatile__("\n\
	lq $8, 0($5)\n\
	lq $9, 16($5)\n\
	lq $10, 32($5)\n\
	lq $11, 48($5)\n\
	pextlw $12, $9, $8\n\
	pextuw $13, $9, $8\n\
	pextlw $14, $11, $10\n\
	pextuw $15, $11, $10\n\
	pcpyld $8, $14, $12\n\
	pcpyud $9, $12, $14\n\
	pcpyld $10, $15, $13\n\
	pcpyud $11, $13, $15\n\
	sq $8, 0($4)\n\
	sq $9, 16($4)\n\
	sq $10, 32($4)\n\
	sq $11, 48($4)\n\
	" : : : "memory");
}
