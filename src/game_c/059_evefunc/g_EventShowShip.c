#include "ee_macros.h"
#include "059_evefunc.h"

void g_EventShowShip(int type, int show, int create)
{
    Gobj *obj;
    sceVu0FVECTOR delta;
    int i;

    for (obj = pGobjHead; obj; obj = obj->next) {
        if (obj->type != type) {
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
                    _sMotEveData.ship[i] = obj;
                    _sMotEveData.ship_angle[i] = ee_div_s((rand() % 360) * 3.1415927410125732f, 180.0f);
                    _sMotEveData.ship_angle[i] = eve_normalize_angle(_sMotEveData.ship_angle[i]);
                    _sMotEveData.ship_position[i][0] = obj->position[0];
                    _sMotEveData.ship_position[i][1] = obj->position[1];
                    _sMotEveData.ship_position[i][2] = obj->position[2];
                }
            }
        } else {
            obj->flags |= 0x20000;
            i = 0;
            while (_sMotEveData.ship[i] != obj) {
                if (++i >= 20) {
                    break;
                }
            }
            if (i < 20) {
                set_splash_ship(i, 0);
                _sMotEveData.ship[i] = 0;
                if (obj) {
                    delta[0] = _sMotEveData.ship_position[i][0];
                    delta[1] = _sMotEveData.ship_position[i][1];
                    delta[2] = _sMotEveData.ship_position[i][2];
                    delta[0] -= obj->position[0];
                    delta[1] -= obj->position[1];
                    delta[2] -= obj->position[2];
                    obj->position[0] = _sMotEveData.ship_position[i][0];
                    obj->position[1] = _sMotEveData.ship_position[i][1];
                    obj->position[2] = _sMotEveData.ship_position[i][2];
                    obj->box[0][0] += delta[0];
                    obj->box[0][1] += delta[1];
                    obj->box[0][2] += delta[2];
                    obj->box[1][0] += delta[0];
                    obj->box[1][1] += delta[1];
                    obj->box[1][2] += delta[2];
                    ee_vu0_rotzyx_trans(obj->matrix, obj->rotation, obj->position);
                }
            }
        }
    }
}
