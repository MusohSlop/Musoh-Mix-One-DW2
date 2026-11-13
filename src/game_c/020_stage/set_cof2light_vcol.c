#include "020_stage.h"

typedef float StageVector[4] __attribute__((aligned(16)));

void set_cof2light_vcol(void)
{
    StageVector cof = { 0.9f, 0.9f, 0.9f, 1.0f };

    sceVu0MulVector(no_ambient, cof, Light_cof[2]);
}
