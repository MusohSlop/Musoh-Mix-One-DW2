/* briefing.c: g_cosPos -- cosine ease interpolation start..end over t in [0,1] */
#include "ee_macros.h"

float g_cosPos(float start, float end, float t)
{
    if (t > 1.0f)
        t = 1.0f;
    if (t < 0.0f)
        t = 0.0f;
    return start + (end - start) * (1.0f - ee_vu0_cos(t * 3.1415927f)) * 0.5f;
}
