#include "ee_macros.h"
#include "region.h"
#if DW2_REGION >= DW2_REGION_EU
/* PAL: the 60 Hz steps x 1.2f, folded in single precision (14.4 is 0x41666667, not 14.4f) */
#define RUN_STEP_WALK (8.0f * 1.2f)
#define RUN_STEP_SLOW (12.0f * 1.2f)
#define RUN_STEP_FAST (20.0f * 1.2f)
#else
#define RUN_STEP_WALK 8.0f
#define RUN_STEP_SLOW 12.0f
#define RUN_STEP_FAST 20.0f
#endif
#include "059_evefunc.h"

void g_EventRunArc(short *cmd)
{
    int i;
    EvrobModel *model;
    float angle;
    float length;
    float step;

    i = 0;
    model = EVROB_MODEL(EvrobLiveID[cmd[0]]);
    while (i < 20 && _sRunArc[i].id != -1)
        i++;
    _sRunArc[i].id = cmd[0];
    angle = -(float)cmd[3];
    length = (float)cmd[2];
    if (cmd[1]) {
        step = RUN_STEP_WALK;
    } else {
        step = model->parent ? RUN_STEP_FAST : RUN_STEP_SLOW;
    }
    length = length * 6.2831854820251465f * angle / 360.0f;
    length /= step;
    length = ee_fabs_mask(length);
    _sRunArc[i].count = (int)length;
    _sRunArc[i].speed = angle * 3.1415927410125732f / 180.0f / (float)_sRunArc[i].count;
}
