#include "ee_macros.h"
#include "058_mobcon.h"

int SetUpDownMobj(Mobj *object)
{
    Cobj *cobj = object->cobj;
    Gobj *gobj = cobj->gobj;

    if (!object->state) {
        object->pos[1] = cobj->u.p.height;
        {
            unsigned char flags = gobj->flags;
            if (!(flags & 1))
                object->phase = ((gobj->flags >> 4) & 1) ? 300 : 0;
            else
                object->phase = ((gobj->flags >> 4) & 1) ? 0 : 300;
        }
        object->state++;
    }
    if (++object->phase >= 600)
        object->phase = 0;
    {
        float dy = ee_vu0_sin((float)object->phase * 0.010471975430846214f + -3.1415927410125732f) * 50.0f;
        gobj->pos[1] = object->pos[1] + dy;
        cobj->u.p.height = object->pos[1] + dy;
        ResetGobjAndCobj(gobj, cobj, 0);
    }
    return 1;
}
