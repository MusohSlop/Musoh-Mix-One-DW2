#include "ee_macros.h"
#include "059_evefunc.h"

void _EventLightReflect(void)
{
    sceVu0FVECTOR v;
    float angle, t, x, y;
    int count;

    if (_sMotEveData.light_reflect) {
        angle = _sMotEveData.light_angle;
        v[0] = ee_vu0_sin(angle);
        v[1] = 0.0f;
        v[2] = ee_vu0_cos(angle);
        v[3] = 1.0f;
        sceVu0Normalize(v, v);
        set_light_vector(2, v);
        count = ++_sMotEveData.light_count;
        if (count < 18) {
            t = count;
            t = (t / 20.0f);
        } else {
            t = ee_vu0_sin((((count - 18) % 90 * 4 - 180) * 3.1415927410125732f / 180.0f));
            t *= 0.25f;
            t += 1.149999976158142f;
        }
        v[0] = t * 128.0f;
        v[1] = _sMotEveData.light_save[2][1];
        v[2] = _sMotEveData.light_save[2][2];
        v[3] = _sMotEveData.light_save[2][3];
        set_light_color(2, v);
        if (count < 18) {
            x = (t / 1.5f);
            y = _sMotEveData.light_base;
            x += y;
            v[0] = x;
            if (x > 0.8999999761581421f)
                v[0] = 0.8999999761581421f;
        } else {
            x = _sMotEveData.light_base;
            y = 0.5999999642372131f;
            x += y;
            v[0] = x;
            if (x > 0.8999999761581421f)
                v[0] = 0.8999999761581421f;
        }
        v[3] = 1.0f;
        v[2] = _sMotEveData.light_base;
        v[1] = _sMotEveData.light_base;
        incdec_light_cof(14, v);
    }
}
