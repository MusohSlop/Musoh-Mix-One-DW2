#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0FTOI4Vector(sceVu0IVECTOR v0, sceVu0FVECTOR v1)
{
	__asm__ __volatile__("\n\
	lqc2 vf4, 0($5)\n\
	vftoi4.xyzw vf5, vf4\n\
	sqc2 vf5, 0($4)\n\
	" : : : "memory");
}
