/* briefing.c: g_sinPos -- ease-in interpolation start..end over t in [0,1] */
#include "ee_macros.h"

float g_sinPos(float start, float end, float t)
{
    if (t > 1.0f)
        t = 1.0f;
    if (t < 0.0f)
        t = 0.0f;
    return start + (end - start) * ee_vu0_sin(t * 1.5707964f);
}
