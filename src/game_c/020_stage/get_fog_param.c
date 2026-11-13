#include "020_stage.h"

void get_fog_param(float *fnear, float *ffar)
{
    *fnear = Fog_inf.fnear;
    *ffar = Fog_inf.ffar;
}
