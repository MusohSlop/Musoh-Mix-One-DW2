#include "247_libvu0.h"

void sceVu0NormalLightMatrix(sceVu0FMATRIX m, sceVu0FVECTOR l0, sceVu0FVECTOR l1, sceVu0FVECTOR l2)
{
	float t;
	sceVu0FVECTOR d;

	t = -1.0f;
	sceVu0ScaleVector(d, l0, t);
	sceVu0Normalize(m[0], d);
	sceVu0ScaleVector(d, l1, t);
	sceVu0Normalize(m[1], d);
	sceVu0ScaleVector(d, l2, t);
	sceVu0Normalize(m[2], d);
	m[3][0] = m[3][1] = m[3][2] = m[3][3] = 0.0f;
	sceVu0TransposeMatrix(m, m);
}
