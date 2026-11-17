#include "059_evefunc.h"
#include "ee_macros.h"

extern int g_ExecEvScheduler(EvStart *data, int mode);
extern float get_height2(float *position, float *normal, void **ground, int mode);

int g_EventCheckStack(void)
{
    EvStart data;
    const EvStack *top;
    sceVu0FVECTOR normal;
    void *ground;
    int count = _sMotEveData.stack_count;
    int kind, stage, mode;
    float angle;

    if ((_sMotEveData.stack_count = count - 1) == 0)
        return 0;
    top = (const EvStack *)((const unsigned char *)&_sMotEveData.stack
                           + (count - 2) * (int)sizeof(EvStack));
    data.kind = kind = top->kind;
    data.stage = stage = top->stage;
    data.mode = mode = top->mode;
    data.angle = angle = top->angle;
    ee_copy16(data.position, top->position);
    _sMotEveData.kind = kind;
    _sMotEveData.name_stage = stage;
    _sMotEveData.mode = mode;
    _sMotEveData.angle = angle;
    ee_copy16(_sMotEveData.position, data.position);
    _sMotEveData.position[1] = get_height2(_sMotEveData.position, normal, &ground, 1);
    return g_ExecEvScheduler(&data, 2);
}
