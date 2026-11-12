#include "ee_macros.h"

void vu0AddVectorAndClamp(float *out, float *left, float *right)
{
    ee_vadd_clamp02(out, left, right);
}
