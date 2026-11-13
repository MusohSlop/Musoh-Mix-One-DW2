#include "247_libvu0.h"

void sceVu0DropShadowMatrix(sceVu0FMATRIX m, sceVu0FVECTOR lp, float a, float b, float c, int mode)
{
	if (mode) {
		float x = lp[0];
		float y = lp[1];
		float z = lp[2];
		float d;

		d = 1.0f - (a * x + b * y + c * z);
		m[0][0] = a * x + d;
		m[1][0] = b * x;
		m[2][0] = c * x;
		m[3][0] = -x;
		m[0][1] = a * y;
		m[1][1] = b * y + d;
		m[2][1] = c * y;
		m[3][1] = -y;
		m[0][2] = a * z;
		m[1][2] = b * z;
		m[2][2] = c * z + d;
		m[3][2] = -z;
		m[0][3] = a;
		m[1][3] = b;
		m[2][3] = c;
		m[3][3] = d - 1.0f;
	} else {
		float x = lp[0];
		float y = lp[1];
		float z = lp[2];
		float d, e;

		d = a * x + b * y + c * z;
		e = -1.0f / d;
		m[0][0] = e * (a * x - d);
		m[1][0] = e * (b * x);
		m[2][0] = e * (c * x);
		m[3][0] = e * -x;
		m[0][1] = e * (a * y);
		m[1][1] = e * (b * y - d);
		m[2][1] = e * (c * y);
		m[3][1] = e * -y;
		m[0][2] = e * (a * z);
		m[1][2] = e * (b * z);
		m[2][2] = e * (c * z - d);
		m[3][2] = e * -z;
		m[0][3] = 0.0f;
		m[1][3] = 0.0f;
		m[2][3] = 0.0f;
		m[3][3] = e * -d;
	}
}
