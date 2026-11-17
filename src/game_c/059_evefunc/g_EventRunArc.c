#include "ee_macros.h"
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
        step = 8.0f;
    } else {
        step = 12.0f;
        if (model->parent)
            step = 20.0f;
    }
    length = length * 6.2831854820251465f * angle / 360.0f;
    length /= step;
    length = ee_fabs_mask(length);
    _sRunArc[i].count = (int)length;
    _sRunArc[i].speed = angle * 3.1415927410125732f / 180.0f / (float)_sRunArc[i].count;
}
