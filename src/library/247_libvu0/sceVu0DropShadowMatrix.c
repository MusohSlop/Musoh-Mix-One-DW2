#include "247_libvu0.h"

/* Draft: register/schedule differs (original keeps a, b in $f16/$f15). */
void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode)
{
	if (mode) {
		float d = 1.0f - (a * lp[0] + b * lp[1] + c * lp[2]);

		m[0][0] = a * lp[0] + d;
		m[0][1] = a * lp[1];
		m[0][2] = a * lp[2];
		m[0][3] = a;
		m[1][0] = b * lp[0];
		m[1][1] = b * lp[1] + d;
		m[1][2] = b * lp[2];
		m[1][3] = b;
		m[2][0] = c * lp[0];
		m[2][1] = c * lp[1];
		m[2][2] = c * lp[2] + d;
		m[2][3] = c;
		m[3][0] = -lp[0];
		m[3][1] = -lp[1];
		m[3][2] = -lp[2];
		m[3][3] = d - 1.0f;
	} else {
		float d = a * lp[0] + b * lp[1] + c * lp[2];
		float e = -1.0f / d;

		m[0][0] = e * (a * lp[0] - d);
		m[0][1] = e * (a * lp[1]);
		m[0][2] = e * (a * lp[2]);
		m[0][3] = 0.0f;
		m[1][0] = e * (b * lp[0]);
		m[1][1] = e * (b * lp[1] - d);
		m[1][2] = e * (b * lp[2]);
		m[1][3] = 0.0f;
		m[2][0] = e * (c * lp[0]);
		m[2][1] = e * (c * lp[1]);
		m[2][2] = e * (c * lp[2] - d);
		m[2][3] = 0.0f;
		m[3][0] = e * (-lp[0]);
		m[3][1] = e * (-lp[1]);
		m[3][2] = e * (-lp[2]);
		m[3][3] = e * (-d);
	}
}
