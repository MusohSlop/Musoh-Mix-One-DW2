#include "ee_macros.h"
#include "058_mobcon.h"

extern void *GetCobjHeap(int);
extern void LinkMobjList(Mobj *);

Mobj *NewMobjList(void)
{
    Mobj *object = GetCobjHeap(sizeof(Mobj));
    Mobj *result;

    if (object != 0) {
        LinkMobjList(object);
        result = object;
        object->landed = 0;
        object->phase = 0;
        object->timer = 0;
        object->state = 0;
        object->b59 = 0;
        return result;
    }
    return 0;
}
