#include "ee_macros.h"
#include "046_situmes.h"

void start_event(int mode, SituGroup *group, int arg)
{
    SituEvent event;
    SituVector normal;

    situation_data.event = 1;
    if (maindata.stage == SITU_EVENT_STAGE && mode == 1)
        mode = 2;
    event.mode = mode;
    if (group->unit == 145) {
        event.position.axis[0] = group->x;
        event.position.axis[1] = -100000.0f;
        event.position.axis[2] = group->z;
        event.position.axis[3] = 1.0f;
        event.position.axis[1] = get_height2(event.position.axis, normal.axis, 0, 0);
        event.heading = group->heading;
        event.kind = unit_data_table[group->data->kind][2];
        event.type = unit_data_table[group->data->kind][4];
        if (mode == 0 && (group->data->side == 4 || group->data->side == 5))
            event.side = 1;
        else
            event.side = 0;
    } else {
        SituUnit *unit = &unit_group[group->unit];
        ee_copy16(&event.position, &unit->position);
        event.heading = unit->heading;
        event.kind = unit->kind;
        event.type = unit->type;
        if (mode == 0 && unit->side == 4)
            event.side = 1;
        else
            event.side = 0;
    }
    if (mode != 5)
        msSeOn(8, 12, 127, 64, 60);
    g_InitEvScheduler(&event, arg);
}
