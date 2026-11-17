#include "017_minimap.h"

void move_minimap_group_focus(void)
{
    int special = gGameMode & 0x10;
    MiniMapData *mm = &mm_data;
    FocusBuff *focus = focus_buff[0][0];
    int side, group, marker;
    float *x = &mm->xy[0][0], *z = &mm->xy[0][1];

    for (side = 0; side < 2; side++) {
        for (group = 0; group < 8; group++) {
            for (marker = 0; marker < 3; marker++, focus++) {
                if (mm->toggle || mm_data.enabled) {
                    if (!special && mm_data.enabled && side == mm->buffer) {
                        if (x[group * 2] == 0.0f && z[group * 2] == 0.0f) {
                            focus->active = 0;
                        } else if (focus->timer < 0) {
                            focus->timer++;
                            focus->x = x[group * 2];
                            focus->active = 0;
                            focus->z = z[group * 2];
                        } else {
                            focus->active = 1;
                        }
                    }
                    if (focus->active) {
                        focus->timer = (focus->timer + 1) % 60;
                        if (!mm_data.enabled || side != mm_data.buffer) {
                            if (focus->timer == 0)
                                focus->active = 0;
                        }
                    }
                } else if (focus->active) {
                    focus->active = 0;
                    focus->timer = 0;
                }
            }
        }
    }
    if (gGameMode & 0x1e0) {
        focus = focus_buff[0][0];
        for (side = 0; side < 2; side++) {
            for (group = 0; group < 8; group++) {
                for (marker = 0; marker < 3; marker++, focus++)
                    focus->active = 0;
            }
        }
    }
}
