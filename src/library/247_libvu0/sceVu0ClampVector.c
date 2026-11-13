#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0ClampVector(sceVu0FVECTOR v0, sceVu0FVECTOR v1, float min, float max)
{
	__asm__ __volatile__("\n\
	mfc1 $8, $f12\n\
	mfc1 $9, $f13\n\
	lqc2 vf6, 0($5)\n\
	qmtc2 $8, vf4\n\
	qmtc2 $9, vf5\n\
	vmaxx.xyzw vf6, vf6, vf4\n\
	vminix.xyzw vf6, vf6, vf5\n\
	sqc2 vf6, 0($4)\n\
	" : : : "memory");
}
