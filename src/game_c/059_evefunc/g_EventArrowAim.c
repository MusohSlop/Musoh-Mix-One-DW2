#include "059_evefunc.h"


#define AIM_ADD(dst, base, angle)                                   \
    if ((angle) > 3.1415927410125732f)                              \
        (dst) = (base) + ((angle) - 6.2831854820251465f);           \
    else if ((angle) <= -3.1415927410125732f)                       \
        (dst) = (base) + ((angle) + 6.2831854820251465f);           \
    else                                                            \
        (dst) = (base) + (angle)

void g_EventArrowAim(unsigned short id, float pitch, float yaw)
{
    EvrobAim *aim;
    float base_x;
    float base_y;

    pitch = pitch * 3.1415927410125732f / 180.0f;
    aim = EVROB_AIM(EvrobLiveID[id]);
    base_x = aim->base_x;
    AIM_ADD(aim->aim_x, base_x, pitch);
    yaw = yaw * 3.1415927410125732f / 180.0f;
    base_y = aim->base_y;
    AIM_ADD(aim->aim_y, base_y, yaw);
    aim->target_x = aim->aim_x;
    aim->target_y = aim->aim_y;
}
