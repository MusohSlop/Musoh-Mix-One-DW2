#include "ee_macros.h"
#include "059_evefunc.h"

void g_EventShootArrowTarget(int sx, int sy, int sz, int tx, int ty, int tz)
{
    sceVu0FVECTOR position;
    sceVu0FVECTOR direction;
    float x, y, z;
    float pitch, yaw;

    position[0] = sx;
    position[1] = sy;
    position[2] = sz;
    position[3] = 1.0f;
    direction[0] = tx - sx;
    direction[1] = ty - sy;
    direction[2] = tz - sz;
    sceVu0Normalize(direction, direction);
    x = direction[0];
    y = direction[1];
    z = direction[2];
    pitch = ee_vu0_atan2(-y, ee_vu0_sqrt(x * x + z * z));
    yaw = ee_vu0_atan2(x, z);
    direction[0] = pitch;
    direction[1] = yaw;
    direction[2] = 0.0f;
    direction[3] = 0.0f;
    SetArrow(position, direction, 0);
}
