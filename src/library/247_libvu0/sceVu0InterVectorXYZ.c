#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0InterVectorXYZ(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2, float r)
{
	__asm__ __volatile__("\n\
	lqc2 vf4, 0($5)\n\
	lqc2 vf5, 0($6)\n\
	mfc1 $8, $f12\n\
	qmtc2 $8, vf6\n\
	vmove.w vf9, vf4\n\
	vaddw.x vf7, vf0, vf0\n\
	vsub.x vf8, vf7, vf6\n\
	vmulax.xyz ACC, vf4, vf6\n\
	vmaddx.xyz vf9, vf5, vf8\n\
	sqc2 vf9, 0($4)\n\
	" : : : "memory");
}
