#include "ee_macros.h"
#include "026_unitalgo.h"
#define PI 3.1415927410125732f
#define PI2 6.2831854820251465f
static __inline__ float Wrap(float angle) { float wrapped; if(angle>PI)wrapped=angle-PI2; else {wrapped=angle;if(wrapped<=-PI)wrapped+=PI2;} return wrapped;}
int rotate_direction_unit(Unit *unit, float angle)
{
    int result = 0;
    float diff, w, s, c;
    if (*unit->status & 0x08000000) {
        if (unit->mount) {
            diff = angle - unit->mount->heading;
            w = Wrap(diff);
            diff = ee_fabs_mask(w);
            if (diff < 0.1745329350233078f) result = 1;
            else if (diff < 1.5707963705062866f || !(*unit->status & 0x80)) {
                float scale;
                ee_vu0_sincos(angle, &s, &c);
                scale = 127.0f;
                unit->moveX = fptosi(s * scale);
                unit->moveZ = fptosi(c * scale);
            }
        }
    } else if (unit->active) {
        float d2;
        diff = angle - unit->desiredHeading;
        w = Wrap(diff);
        d2 = ee_fabs_mask(w);
        if (d2 < 0.1745329350233078f) result = 1;
        else if (d2 < 1.5707963705062866f || !(*unit->status & 0x80)) {
            float scale;
            ee_vu0_sincos(angle, &s, &c);
                scale = 127.0f;
            unit->moveX = fptosi(s * scale);
            unit->moveZ = fptosi(c * scale);
        }
    } else {
        unit->desiredHeading = angle;
        result = 1;
    }
    return result;
}
