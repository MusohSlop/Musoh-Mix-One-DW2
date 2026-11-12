#include "ee_macros.h"
#include "060_briefing.h"

#define PI 3.1415927f
#define PI2 6.2831855f

static __inline__ int GetGeneralSlot(int side, int general)
{
    int i, slot = side == 0 ? 0 : 12;

    for (i = 0; i < 12; i++) {
        if (check_on_game(side, i) >= 5) {
            if (i == general)
                break;
            slot++;
        }
    }
    return slot;
}

void set_briefing_model(int camera)
{
    float position[4];
    int side, i, count;

    for (side = 0; side < 2; side++) {
        for (i = 0; i < 12; i++) {
            if (check_on_game(side, i) >= 5)
                brbuf->state[GetGeneralSlot(side, i)] = 1;
        }
    }
    if (brbuf->player < 0)
        brbuf->state[GetGeneralSlot(0, brbuf->player)] = 1;
    count = brbuf->stage6628 + (brbuf->stage6628 > 0 && brbuf->mode6618 == 1);
    switch (count) {
    case 3:
        side = 0;
        goto mark_leader;
    case 4:
        side = 1;
    mark_leader:
        brbuf->state[GetGeneralSlot(side, brbuf->leader[side])] = 3;
        break;
    case 5:
        if (check_on_game(0, brbuf->player) >= 5)
            brbuf->state[GetGeneralSlot(0, brbuf->player)] = 3;
        break;
    }
    if (camera) {
        float *view = brbuf->camera;
        float *target = brbuf->target;

        if (view[2] < -PI)
            view[2] += PI2;
        else if (view[2] >= PI)
            view[2] -= PI2;
        position[0] = ee_vu0_sin(view[2]) * view[0] + target[0];
        position[1] = -view[1] + target[1];
        position[2] = ee_vu0_cos(view[2]) * -view[0] + target[2];
        position[3] = 1.0f;
        SetCameraPos(position);
        SetCameraInt(target);
        SetView();
        make_stage_clip_matrix();
    }
}
