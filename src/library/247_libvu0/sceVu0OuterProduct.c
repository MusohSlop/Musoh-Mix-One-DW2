#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0OuterProduct(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2)
{
	__asm__ __volatile__("\n\
	lqc2 vf4, 0($5)\n\
	lqc2 vf5, 0($6)\n\
	vopmula.xyz ACC, vf4, vf5\n\
	vopmsub.xyz vf6, vf5, vf4\n\
	vsub.w vf6, vf6, vf6\n\
	sqc2 vf6, 0($4)\n\
	" : : : "memory");
}
