#include "059_evefunc.h"

void vertex_param_set(int id, float roll, float speed, float yaw, float pitch);

void g_EventFlagSwing(short *cmd)
{
    float pitch, yaw, roll;

    pitch = -(float)cmd[1] * 3.1415927410125732f / 180.0f;
    {
        float result;
        if (pitch > 3.1415927410125732f)
            result = pitch - 6.2831854820251465f;
        else {
            result = pitch;
            if (result <= -3.1415927410125732f)
                result += 6.2831854820251465f;
        }
        pitch = result;
    }
    yaw = (float)cmd[3] * 3.1415927410125732f / 180.0f;
    {
        float result;
        if (yaw > 3.1415927410125732f)
            result = yaw - 6.2831854820251465f;
        else {
            result = yaw;
            if (result <= -3.1415927410125732f)
                result += 6.2831854820251465f;
        }
        yaw = result;
    }
    roll = (float)cmd[4] * 3.1415927410125732f / 180.0f;
    {
        float result;
        if (roll > 3.1415927410125732f)
            result = roll - 6.2831854820251465f;
        else {
            result = roll;
            if (result <= -3.1415927410125732f)
                result += 6.2831854820251465f;
        }
        roll = result;
    }
    vertex_param_set(cmd[5], roll, (float)cmd[2], yaw, pitch);
}
