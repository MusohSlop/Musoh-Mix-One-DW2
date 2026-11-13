#include "ee_macros.h"
#include "059_evefunc.h"

void g_EventMoveShip(int type, float speed)
{
    Gobj *obj;
    int i;

    for (obj = pGobjHead; obj; obj = obj->next) {
        if (type != obj->type)
            continue;
        for (i = 0; i < 20; i++)
            if (obj == _sMotEveData.ship[i])
                break;
        if (i < 20) {
            _sMotEveData.ship_scale[i] = speed;
            if (ee_fabs_mask(speed) > 2.0f)
                set_splash_ship(i, 1);
            else
                set_splash_ship(i, 0);
        }
    }
}
