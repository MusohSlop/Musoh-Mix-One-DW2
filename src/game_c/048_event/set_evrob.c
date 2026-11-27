#include "region.h"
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
#if DW2_REGION >= DW2_REGION_EU
        /* PAL: stop one frame step (the float at motion + 8, padding in 048_event.h) before the end */
        if (fptosi(object->model.motion.frame) >=
            fptosi((float)(unsigned)motion->data->frames - ((float *)motion)[2])) {
            model->state = 0;
        }
#else
        if (fptosi(object->model.motion.frame) >= motion->data->frames - 1) {
            model->state = 0;
        }
#endif
        break;
    }
}
