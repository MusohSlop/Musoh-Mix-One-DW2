#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
int sceVu0ClipScreen3(sceVu0FVECTOR v0, sceVu0FVECTOR v1, sceVu0FVECTOR v2)
{
	__asm__ __volatile__("\n\
	vsub.xyzw vf4, vf0, vf0\n\
	lui $2, 0x4580\n\
	dsll $2, $2, 0x10\n\
	ori $2, $2, 0x4580\n\
	dsll $2, $2, 0x10\n\
	lqc2 vf6, 0($4)\n\
	lqc2 vf8, 0($5)\n\
	lqc2 vf9, 0($6)\n\
	qmtc2 $2, vf7\n\
	ctc2 $0, $16\n\
	vsub.xyw vf5, vf6, vf4\n\
	vsub.xy vf5, vf7, vf6\n\
	vsub.xyw vf5, vf8, vf4\n\
	vsub.xy vf5, vf7, vf8\n\
	vsub.xyw vf5, vf9, vf4\n\
	vsub.xy vf5, vf7, vf9\n\
	vnop\n\
	vnop\n\
	vnop\n\
	vnop\n\
	vnop\n\
	cfc2 $2, $16\n\
	andi $2, $2, 0xc0\n\
	" : : : "memory");
}
