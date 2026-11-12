#include "ee_macros.h"
#include "058_mobcon.h"

int SetMobjRot(Mobj *object, int axis, unsigned short count, float step)
{
    Cobj *cobj = object->cobj;
    Gobj *gobj = cobj->gobj;

    if (++object->phase < count) {
        gobj->rot[axis] += step;
        cobj->rot[axis] += step;
        ClampVectorRot(gobj->rot);
        ClampVectorRot(cobj->rot);
        mobcon_reset_gobj_and_cobj(gobj, cobj, 1);
        return 1;
    }
    return 0;
}
