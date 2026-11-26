#include "region.h"
#include "ee_macros.h"
#include "059_evefunc.h"

extern int g_ExecEvScheduler(EvStart *data, int mode);

int g_EventCheckStack(void)
{
    EvStart data;
    EvStack *top;
    sceVu0FVECTOR spare;    /* never used; the original frame reserves this slot at sp+0x20 */
    sceVu0FVECTOR normal;
    int ground;
    int count = _sMotEveData.stack_count;
    int kind, stage, mode;
    float angle;

    if ((_sMotEveData.stack_count = count - 1) == 0)
        return 0;
    top = (EvStack *)((char *)_sMotEveData.stack + (count - 2) * 32);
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
#if DW2_REGION >= DW2_REGION_US
    g_ExecEvScheduler(&data, 2);
    return 1;
#else
    return g_ExecEvScheduler(&data, 2);
#endif
}
