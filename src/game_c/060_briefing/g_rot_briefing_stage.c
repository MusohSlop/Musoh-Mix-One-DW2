/* briefing.c: g_rot_briefing_stage -- orbit the briefing camera around target */
#include "ee_macros.h"
#include "060_briefing.h"

void g_rot_briefing_stage(float *camera, float *target)
{
    float position[4];
    float angle, distance, sine;

    if (camera[2] < -3.1415927f)
        camera[2] += 6.2831855f;
    else if (camera[2] >= 3.1415927f)
        camera[2] -= 6.2831855f;
    angle = camera[2];
    sine = ee_vu0_sin(angle);
    distance = camera[0];
    position[0] = sine * distance + target[0];
    position[1] = -camera[1] + target[1];
    position[2] = ee_vu0_cos(angle) * -distance + target[2];
    position[3] = 1.0f;
    SetCameraPos(position);
    SetCameraInt(target);
    SetView();
    make_stage_clip_matrix();
}
