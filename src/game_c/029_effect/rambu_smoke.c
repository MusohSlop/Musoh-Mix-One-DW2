#include "ee_macros.h"
#include "029_effect.h"

void rambu_smoke(float *position)
{
    sceVu0FVECTOR velocity;
    sceVu0FVECTOR point;
    float speed, angle;
    int i;

    for (i = 0; i < 64; i++) {
        speed = rand() * (1.0f / 2147483648.0f);
        speed *= EFFECT_HZ(18.0f, 21.6f);
        angle = rand() * 6.2831854820251465f * (1.0f / 2147483648.0f);
        velocity[0] = ee_vu0_cos(angle);
        velocity[1] = 0.0f;
        velocity[2] = ee_vu0_sin(angle);
        velocity[3] = 0.0f;
        sceVu0Normalize(velocity, velocity);
        sceVu0ScaleVector(point, velocity, rand() * 100.0f * (1.0f / 2147483648.0f));
        sceVu0ScaleVector(velocity, velocity, speed);
        ee_vadd_xyzw(point, position, point);
        init_ramsmo_loop(point, velocity);
    }
}
