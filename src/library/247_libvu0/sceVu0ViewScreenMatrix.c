#include "247_libvu0.h"

/* 991111-01 cc1: emits the nop;nop prefix of the original div.s natively. */
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
			    float zmin, float zmax, float nearz, float farz)
{
	float az, cz;
	sceVu0FMATRIX mt;

	cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
	az = farz * nearz * (-zmin + zmax) / (-nearz + farz);

	sceVu0UnitMatrix(m);
	m[0][0] = scrz;
	m[1][1] = scrz;
	m[2][2] = 0.0f;
	m[3][2] = 1.0f;
	m[2][3] = 1.0f;
	m[3][3] = 0.0f;

	sceVu0UnitMatrix(mt);
	mt[0][0] = ax;
	mt[1][1] = ay;
	mt[2][2] = az;
	mt[3][0] = cx;
	mt[3][1] = cy;
	mt[3][2] = cz;

	sceVu0MulMatrix(m, mt, m);
}
