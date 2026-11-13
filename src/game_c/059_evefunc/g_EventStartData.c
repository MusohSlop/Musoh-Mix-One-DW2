#include "ee_macros.h"
#include "059_evefunc.h"

int g_EventStartData(EvStart *data)
{
    EvStack *entry;
    sceVu0FVECTOR normal;
    int ground;
    int count, top;

    if (_sMotEveData.stack_count >= 10)
        return 0;
    count = _sMotEveData.stack_count++;
    top = count - 1;
    if (count != 0) {
        entry = &_sMotEveData.stack[top];
        entry->kind = data->kind;
        entry->angle = data->angle;
        entry->stage = data->stage;
        entry->mode = data->mode;
        ee_copy16(entry->position, data->position);
        entry->position[1] = get_height2(entry->position, normal, &ground, 1);
        return 0;
    }
    eve_set_common(data);
    return 1;
}
