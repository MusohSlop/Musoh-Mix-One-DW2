#include "024_ddinit.h"

void release_chara_data(void)
{
    int i;

    for (i = 0; i < 39; i++)
        FreeModelData(&gModelData[i]);
    if (gPlayerMotion)
        free(gPlayerMotion);
    for (i = 0; i < 24; i++)
        FreeMotionData(&gMotionData[i]);
    FreeDispBuffer();
    release_event_motion();
}
