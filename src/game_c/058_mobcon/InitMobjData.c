#include "ee_macros.h"
#include "058_mobcon.h"

void InitMobjData(Mobj *object)
{
    Cobj *cobj = object->cobj;
    Gobj *gobj = cobj->gobj;
    int i;

    switch (object->type) {
    case 5:
        gobj->attr |= 0x20000;
        cobj->flags &= ~1;
        ee_copy16(object->vel, nullVector);
        object->phase = 0;
        object->timer = (rand() % 6) * MOBCON_HZ(60, 50);
        ee_copy16(object->pos, gobj->pos);
        ee_copy16(object->min, gobj->min);
        ee_copy16(object->max, gobj->max);
        break;
    case 4:
        cobj->rot[0] = gobj->rot[0] = 1.3962634801864624f;
        gobj->min[1] -= 1000.0f;
        mobcon_reset_gobj_and_cobj(gobj, cobj, 1);
        break;
    case 11:
        pMovingMobj = object;
        for (i = 0; i < 4; i++) {
            SetCobjListInField(cobj, 3, 6, i);
            SetCobjListInField(cobj, 4, 6, i);
        }
        break;
    }
}
