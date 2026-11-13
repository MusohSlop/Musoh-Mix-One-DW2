#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
float sceVu0InnerProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
	__asm__ __volatile__("\n\
	lqc2 vf4, 0($4)\n\
	lqc2 vf5, 0($5)\n\
	vmul.xyz vf5, vf4, vf5\n\
	vaddy.x vf5, vf5, vf5\n\
	vaddz.x vf5, vf5, vf5\n\
	qmfc2 $2, vf5\n\
	mtc1 $2, $f0\n\
	" : : : "memory");
}
