#include "ee_macros.h"
#include "059_evefunc.h"

extern int g_ExecEvScheduler(EvStart *data, int mode);

int g_EventCheckStack(void)
{
    EvStart data;
    EvStack *top;

    if (--_sMotEveData.stack_count == 0)
        return 0;
    top = &_sMotEveData.stack[_sMotEveData.stack_count - 1];
    data.kind = top->kind;
    data.stage = top->stage;
    data.mode = top->mode;
    data.angle = top->angle;
    ee_copy16(data.position, top->position);
    eve_set_common(&data);
    return g_ExecEvScheduler(&data, 2);
}
