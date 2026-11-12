#include "ee_macros.h"
#include "059_evefunc.h"

void _EventMoveShipUnit(void)
{
    sceVu0FVECTOR v;
    Gobj *obj;
    float prev, angle, scale, d;
    int i;

    for (i = 0; i < 20; i++) {
        obj = _sMotEveData.ship[i];
        if (obj) {
            angle = _sMotEveData.ship_angle[i];
            prev = angle;
            angle -= 0.10471975803375244f;
            angle = eve_normalize_angle(angle);
            v[0] = -ee_vu0_sin(obj->rotation[1]);
            v[1] = 0.0f;
            scale = _sMotEveData.ship_scale[i];
            if (v[1] <= scale) {
                d = ee_vu0_sin(prev) - ee_vu0_sin(angle);
                v[1] = scale * d + d;
            }
            v[2] = -ee_vu0_cos(obj->rotation[1]);
            sceVu0Normalize(v, v);
            v[0] = -ee_vu0_sin(obj->rotation[1]) * scale;
            v[1] = (ee_vu0_sin(prev) - ee_vu0_sin(angle)) * 12.0f;
            v[2] = -ee_vu0_cos(obj->rotation[1]) * scale;
            obj->position[0] += v[0];
            obj->position[1] += v[1];
            obj->position[2] += v[2];
            obj->box[0][0] += v[0];
            obj->box[0][1] += v[1];
            obj->box[0][2] += v[2];
            obj->box[1][0] += v[0];
            obj->box[1][1] += v[1];
            obj->box[1][2] += v[2];
            ee_vu0_rotzyx_trans(obj->matrix, obj->rotation, obj->position);
            _sMotEveData.ship_angle[i] += 0.10471975803375244f;
            _sMotEveData.ship_angle[i] = eve_normalize_angle(_sMotEveData.ship_angle[i]);
        }
    }
}
