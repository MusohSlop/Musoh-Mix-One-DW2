#include "247_libvu0.h"

/* Whole-function asm (exact-asm): hand-written VU0 block (own labels, j, li.s literal in .lit4);
   instruction text from the SLPM_620.05 listing. */
static void _sceVu0ecossin(float t)
{
	__asm__ __volatile__("\n\
	.set noreorder\n\
	lui $8, %%hi(S5432)\n\
	addiu $8, $8, %%lo(S5432)\n\
	lqc2 vf5, 0($8)\n\
	vmr32.w vf6, vf6\n\
	vaddx.x vf4, vf0, vf6\n\
	vmul.x vf6, vf6, vf6\n\
	vmulx.yzw vf4, vf4, vf0\n\
	vmulw.xyzw vf8, vf5, vf6\n\
	vsub.xyzw vf5, vf0, vf0\n\
	vmulx.xyzw vf8, vf8, vf6\n\
	vmulx.xyz vf8, vf8, vf6\n\
	vaddw.x vf4, vf4, vf8\n\
	vmulx.xy vf8, vf8, vf6\n\
	vaddz.x vf4, vf4, vf8\n\
	vmulx.x vf8, vf8, vf6\n\
	vaddy.x vf4, vf4, vf8\n\
	vaddx.x vf4, vf4, vf8\n\
	vaddx.xy vf4, vf5, vf4\n\
	vmul.x vf7, vf4, vf4\n\
	vsubx.w vf7, vf0, vf7\n\
	vsqrt Q, vf7w\n\
	vwaitq\n\
	bnez $7, 1f\n\
	vaddq.x vf7, vf0, Q\n\
	b 2f\n\
	vaddx.x vf4, vf5, vf7\n\
1:\n\
	vsubx.x vf4, vf5, vf7\n\
2:\n\
	.set reorder\n\
	" : : : "memory");
}
