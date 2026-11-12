#include "ee_macros.h"
#include "058_mobcon.h"

int SetMobjPos(Mobj *object, int axis, unsigned short count, float step)
{
    Cobj *cobj = object->cobj;
    Gobj *gobj = cobj->gobj;

    if (++object->phase < count) {
        gobj->pos[axis] += step;
        cobj->u.pos[axis] += step;
        gobj->min[axis] += step;
        gobj->max[axis] += step;
        mobcon_reset_gobj_and_cobj(gobj, cobj, 0);
        return 1;
    }
    return 0;
}
