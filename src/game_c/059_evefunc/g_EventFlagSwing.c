#include "059_evefunc.h"

void vertex_param_set(int id, float roll, float speed, float yaw, float pitch);

void g_EventFlagSwing(short *cmd)
{
    float pitch, yaw, roll;

    pitch = eve_wrap_angle(-(float)cmd[1] * 3.1415927410125732f / 180.0f);
    yaw = eve_wrap_angle((float)cmd[3] * 3.1415927410125732f / 180.0f);
    roll = eve_wrap_angle((float)cmd[4] * 3.1415927410125732f / 180.0f);
    vertex_param_set(cmd[5], roll, (float)cmd[2], yaw, pitch);
}
