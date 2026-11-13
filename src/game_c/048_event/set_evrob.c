#include "048_event.h"

void set_evrob(Evrob *object)
{
    EvModel *model = &object->model;
    EvMotion *motion = &object->model.motion;

    if (EndEventDeadFlag_rob) {
        EvrobLiveID[model->id] = 0;
        if (motion->weapon) {
            KillHorse(motion->weapon);
        }
        UnlinkList(object);
        return;
    }
    if (model->state) {
        run_frame(motion);
        set_motion_effect(model);
    }
    switch (model->state) {
    case 0:
        break;
    case 2:
        break;
    case 3:
        if (fptosi(object->model.motion.frame) >= motion->data->frames - 1) {
            model->state = 0;
        }
        break;
    }
}
