#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0ScaleVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float t)
{
	__asm__ __volatile__("\n\
	lqc2 vf4, 0($5)\n\
	mfc1 $8, $f12\n\
	qmtc2 $8, vf5\n\
	vmulx.xyzw vf6, vf4, vf5\n\
	sqc2 vf6, 0($4)\n\
	" : : : "memory");
}
