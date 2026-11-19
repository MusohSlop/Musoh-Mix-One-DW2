#include "048_event.h"

/* FAKEMATCH: frame and hframe are unused float parameters (the function is only reached through a
   pointer table, so its callers cannot be checked). Their dead clamps keep them live across the
   change_motion_type calls until register allocation, which puts them in the call-saved $f20/$f21;
   the clamps die after reload, leaving the original's unused $f20/$f21 saves and 144-byte frame. */
void set_motion_evrob_obj(u8 id, s8 type, u8 motion, u8 loop, s8 horsetype, u8 horsemotion,
                          float frame, float hframe)
{
    Evrob *object = EvrobLiveID[id];
    EvModel *model;
    EvMotion *work;
    EvMotion *horse;

    if (!object)
        return;
    model = &object->model;
    work = &model->motion;
    if (type > 0) {
        if (model->type != type) {
            model->type = type;
            change_motion_type(work, model->type);
        }
        /* FAKEMATCH: dead clamp of the unused frame parameter (see above). */
        if (frame < 1.0f)
            frame = 1.0f;
        set_next_motion(object->model.motion.frame, motion, work);
        model->state = loop ? 3 : 2;
    }
    if (horsetype > 0 && work->weapon) {
        horse = work->weapon;
        if (horsetype == 26) {
            change_motion_type(horse, 26);
        } else {
            change_motion_type(horse, -1);
        }
        /* FAKEMATCH: dead clamp of the unused hframe parameter (see above). */
        if (hframe < 1.0f)
            hframe = 1.0f;
        set_next_motion(horse->frame, horsemotion, horse);
    }
}
