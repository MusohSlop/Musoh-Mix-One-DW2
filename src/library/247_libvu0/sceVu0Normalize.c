#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0Normalize(sceVu0FVECTOR v0, sceVu0FVECTOR v1)
{
	__asm__ __volatile__("\n\
	lqc2 vf4, 0($5)\n\
	vmul.xyz vf5, vf4, vf4\n\
	vaddy.x vf5, vf5, vf5\n\
	vaddz.x vf5, vf5, vf5\n\
	vsqrt Q, vf5x\n\
	vwaitq\n\
	vaddq.x vf5, vf0, Q\n\
	vdiv Q, vf0w, vf5x\n\
	vsub.xyzw vf6, vf0, vf0\n\
	vwaitq\n\
	vmulq.xyz vf6, vf4, Q\n\
	sqc2 vf6, 0($4)\n\
	" : : : "memory");
}
