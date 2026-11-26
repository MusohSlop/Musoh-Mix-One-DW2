#include "region.h"
#include "017_minimap.h"

extern int fptosi(float);

void set_situation_minimap(int on, float (*xy)[2])
{
    int i, j, changed;

    mm_data.force = 0;
    if (xy == 0 || on == 0 || (fptosi(xy[0][0]) == 0 && fptosi(xy[0][1]) == 0)) {
        mm_data.enabled = 0;
        return;
    }
    if (on) {
#if DW2_REGION >= DW2_REGION_US
        /* US: a map that was off is always redrawn. */
        if (mm_data.enabled != 0) {
            changed = 0;
            i = 0;
            do {
                if (fptosi(mm_data.xy[i][0]) != fptosi(xy[i][0]) ||
                    fptosi(mm_data.xy[i][1]) != fptosi(xy[i][1])) {
                    changed = 1;
                    break;
                }
                i++;
            } while (i < 8);
        } else {
            changed = 1;
        }
        mm_data.enabled = 1;
#else
        mm_data.enabled = 1;
        changed = 0;
        i = 0;
        do {
            if (fptosi(mm_data.xy[i][0]) != fptosi(xy[i][0]) ||
                fptosi(mm_data.xy[i][1]) != fptosi(xy[i][1])) {
                changed = 1;
                break;
            }
            i++;
        } while (i < 8);
#endif
        if (changed) {
            mm_data.force = 1;
            mm_data.buffer ^= 1;
            for (i = 0; i < 8; i++) {
                mm_data.xy[i][0] = xy[i][0];
                mm_data.xy[i][1] = xy[i][1];
                if (xy[i][0] != 0.0f || xy[i][1] != 0.0f) {
                    for (j = 0; j < 3; j++) {
                        focus_buff[mm_data.buffer][i][j].timer = -1 - j * 20;
                    }
                }
            }
        }
    }
}
