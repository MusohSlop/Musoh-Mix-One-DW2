#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0CopyVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
	__asm__ __volatile__("\n\
	lwc1 $f0, 0($5)\n\
	swc1 $f0, 0($4)\n\
	lwc1 $f1, 4($5)\n\
	swc1 $f1, 4($4)\n\
	lwc1 $f0, 8($5)\n\
	swc1 $f0, 8($4)\n\
	" : : : "memory");
}
