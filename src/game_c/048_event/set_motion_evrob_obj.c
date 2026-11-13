#include "048_event.h"

void set_motion_evrob_obj(u8 id, s8 type, u8 motion, u8 loop, s8 horsetype, u8 horsemotion)
{
    Evrob *object = EvrobLiveID[id];
    EvModel *model;
    EvMotion *work;
    EvMotion *horse;

    if (object) {
        model = &object->model;
        work = &object->model.motion;
        if (type > 0) {
            if (model->type != type) {
                model->type = type;
                change_motion_type(work, (u8)type);
            }
            set_next_motion(object->model.motion.frame, motion, work);
            model->state = loop ? 3 : 2;
        }
        if (horsetype > 0 && (horse = work->weapon)) {
            if (horsetype == 26) {
                change_motion_type(horse, 26);
            } else {
                change_motion_type(horse, -1);
            }
            set_next_motion(horse->frame, horsemotion, horse);
        }
    }
}
