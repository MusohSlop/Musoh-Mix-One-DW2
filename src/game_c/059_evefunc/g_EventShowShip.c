#include "ee_macros.h"
#include "059_evefunc.h"

static __inline__ void copy_xyz(float *destination, const float *source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
}

static __inline__ void restore_ship_position(Gobj *obj, int index)
{
    sceVu0FVECTOR delta;
    if (obj) {
        float *position = _sMotEveData.ship_position[index];
        copy_xyz(delta, position);
        delta[0] -= obj->position[0];
        delta[1] -= obj->position[1];
        delta[2] -= obj->position[2];
        copy_xyz(obj->position, position);
        obj->box[0][0] += delta[0];
        obj->box[0][1] += delta[1];
        obj->box[0][2] += delta[2];
        obj->box[1][0] += delta[0];
        obj->box[1][1] += delta[1];
        obj->box[1][2] += delta[2];
        ee_vu0_rotzyx_trans(obj->matrix, obj->rotation, obj->position);
    }
}

void g_EventShowShip(int type, int show, int create)
{
    Gobj *obj;
    int i;

    for (obj = pGobjHead; obj; obj = obj->next) {
        if (type != obj->type) {
            continue;
        }
        if (show) {
            obj->flags &= ~0x20000;
            if (create) {
                for (i = 0; i < 20; i++) {
                    if (!_sMotEveData.ship[i]) {
                        break;
                    }
                }
                if (i < 20) {
                    float value;
                    _sMotEveData.ship[i] = obj;
                    value = ((rand() % 360) * 3.1415927410125732f) / 180.0f;
                    _sMotEveData.ship_angle[i] = value;
                    {
                        float *angle = &_sMotEveData.ship_angle[i];
                        if (value > 3.1415927410125732f)
                            value -= 6.2831854820251465f;
                        else if (value <= -3.1415927410125732f)
                            value += 6.2831854820251465f;
                        *angle = value;
                    }
                    copy_xyz(_sMotEveData.ship_position[i], obj->position);
                }
            }
        } else {
            obj->flags |= 0x20000;
            for (i = 0; i < 20; i++) {
                if (obj == _sMotEveData.ship[i])
                    break;
            }
            if (i < 20) {
                set_splash_ship(i, 0);
                _sMotEveData.ship[i] = 0;
                restore_ship_position(obj, i);
            }
        }
    }
}
