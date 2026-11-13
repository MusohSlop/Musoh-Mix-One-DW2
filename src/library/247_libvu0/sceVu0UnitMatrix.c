#include "247_libvu0.h"

/* Whole-function asm (exact-asm): the original body is one hand-written VU0 macro-mode block
   with no compiler-generated code; instruction text from the SLPM_620.05 listing at its address. */
void sceVu0UnitMatrix(sceVu0FMATRIX m0)
{
	__asm__ __volatile__("\n\
	vsub.xyzw vf4, vf0, vf0\n\
	vadd.w vf4, vf4, vf0\n\
	vmr32.xyzw vf5, vf4\n\
	vmr32.xyzw vf6, vf5\n\
	vmr32.xyzw vf7, vf6\n\
	sqc2 vf4, 48($4)\n\
	sqc2 vf5, 32($4)\n\
	sqc2 vf6, 16($4)\n\
	sqc2 vf7, 0($4)\n\
	" : : : "memory");
}
