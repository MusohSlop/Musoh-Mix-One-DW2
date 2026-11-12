#include "ee_macros.h"
#include "058_mobcon.h"

int SetUpDownMobj(MovingMobj *object)
{
    WrappedMobj *wrapped = object->wrapped;
    InnerMobj *inner = wrapped->inner;

    if (!object->state) {
        object->height = wrapped->height;
        object->phase = !(inner->flags & 1) ? (((inner->flags >> 4) & 1) ? 300 : 0)
                                            : (((inner->flags >> 4) & 1) ? 0 : 300);
        object->state++;
    }
    if (++object->phase >= 600)
        object->phase = 0;
    {
        float dy = ee_vu0_sin((float)object->phase * 0.010471975430846214f + -3.1415927410125732f) * 50.0f;
        inner->height = object->height + dy;
        wrapped->height = object->height + dy;
        ResetGobjAndCobj(inner, wrapped, 0);
    }
    return 1;
}
