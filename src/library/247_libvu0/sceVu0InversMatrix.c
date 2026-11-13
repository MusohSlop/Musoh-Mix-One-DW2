#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0InversMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1)
{
	__asm__ __volatile__("\n\
	lq $8, 0($5)\n\
	lq $9, 16($5)\n\
	lq $10, 32($5)\n\
	lqc2 vf4, 48($5)\n\
	vmove.xyzw vf5, vf4\n\
	vsub.xyz vf4, vf4, vf4\n\
	vmove.xyzw vf9, vf4\n\
	qmfc2 $11, vf4\n\
	pextlw $12, $9, $8\n\
	pextuw $13, $9, $8\n\
	pextlw $14, $11, $10\n\
	pextuw $15, $11, $10\n\
	pcpyld $8, $14, $12\n\
	pcpyud $9, $12, $14\n\
	pcpyld $10, $15, $13\n\
	qmtc2 $8, vf6\n\
	qmtc2 $9, vf7\n\
	qmtc2 $10, vf8\n\
	vmulax.xyz ACC, vf6, vf5\n\
	vmadday.xyz ACC, vf7, vf5\n\
	vmaddz.xyz vf4, vf8, vf5\n\
	vsub.xyz vf4, vf9, vf4\n\
	sq $8, 0($4)\n\
	sq $9, 16($4)\n\
	sq $10, 32($4)\n\
	sqc2 vf4, 48($4)\n\
	" : : : "memory");
}
