#include "ee_macros.h"
#include "033_locus.h"

extern float ApproxCoeffA[4][4];
extern float ApproxCoeffB[4][8];

void make_approx_func(float *samples, float *coefficients)
{
    float b[4];
    float x[4];
    float sum;
    int i, j;

    for (i = 0; i < 4; i++) {
        int j;
        b[i] = 0.0f;
        for (j = 0; j < 8; j++)
            b[i] += samples[j] * ApproxCoeffB[i][j];
    }
    for (i = 1; i < 4; i++) {
        sum = 0.0f;
        for (j = 0; j < i; j++)
            sum += ApproxCoeffA[j][i] * b[j];
        b[i] -= sum;
    }
    for (i = 3; i >= 0; i--) {
        sum = 0.0f;
        for (j = i + 1; j < 4; j++)
            sum += ApproxCoeffA[i][j] * x[j];
        x[i] = ee_div_s(b[i], ApproxCoeffA[i][i]) - sum;
    }
    coefficients[3] = x[0];
    coefficients[2] = x[1];
    coefficients[1] = x[2];
    coefficients[0] = x[3];
}
